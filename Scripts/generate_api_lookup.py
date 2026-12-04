import re
import sys
from collections import defaultdict
from pathlib import Path

CLASS_BLOCK_RE = re.compile(r'\bclass_<\s*([A-Za-z0-9_]+)(?:\s*,\s*[^>]+)?\s*>\s*\(\s*"([^"]+)"\s*\)')
DEF_CALL_RE = re.compile(r'(?:\.def|def)\s*\(\s*"([^"]+)"\s*,')
WRAP_FUNC_RE = re.compile(r'\bvoid\s+(?:([A-Za-z0-9_]+)::)?wrapForLua\s*\(')


def strip_l_prefix(cpp_cls: str) -> str:
    if len(cpp_cls) > 1 and cpp_cls.startswith("L") and cpp_cls[1].isupper():
        return cpp_cls[1:]
    return cpp_cls


def find_matching_paren(text: str, open_idx: int) -> int:
    depth = 0
    in_str = False
    escape = False
    for i in range(open_idx, len(text)):
        ch = text[i]
        if in_str:
            if escape:
                escape = False
            elif ch == "\\":
                escape = True
            elif ch == '"':
                in_str = False
            continue
        if ch == '"':
            in_str = True
        elif ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
            if depth == 0:
                return i
    return -1


def clean_param_type(raw_param: str) -> str:
    p = raw_param.strip()
    if not p or p == "void":
        return ""
    # Strip default values if any
    if "=" in p:
        p = p.split("=", 1)[0].strip()
    # Normalize common C++ / JUCE / Luabind types
    p = re.sub(r'\bjuce::', '', p)
    p = re.sub(r'\bluabind::object(?:\s+const)?\s*&?', 'function', p)
    p = re.sub(r'\bconst\b', '', p)
    p = p.replace("&", "").strip()
    p = re.sub(r'\s+', ' ', p)
    # Remove trailing parameter name if present (e.g. "float angle" -> "float", keep "Component*")
    if "*" not in p and " " in p:
        parts = p.rsplit(" ", 1)
        # Keep two-word primitive types like "unsigned int" or "long double"
        if parts[0] not in {"unsigned", "signed", "long", "short"}:
            p = parts[0]
    return p


def extract_signature_from_arg(arg_text: str) -> str:
    """Extract '(...)' parameter list from a cast like '(Ret (Cls::*)(float, float) const)' or return '()'."""
    arg = arg_text.strip()
    # Look for function signature parentheses inside a cast: ')('
    m = re.search(r'\)\s*\(([^()]*)\)', arg)
    if m:
        raw_params = [x.strip() for x in m.group(1).split(",") if x.strip()]
        cleaned = [clean_param_type(x) for x in raw_params]
        cleaned = [x for x in cleaned if x]
        return f"({', '.join(cleaned)})"
    return "()"


def parse_bindings_from_file(cpp_file: Path):
    text = cpp_file.read_text(encoding="utf-8", errors="replace")
    if "wrapForLua" not in text:
        return []

    results = []
    # Find class_<...>("LuaName") spans to determine Lua class name and whether inside .scope[...]
    for cls_m in CLASS_BLOCK_RE.finditer(text):
        cpp_cls = cls_m.group(1)
        lua_cls = cls_m.group(2)
        start_pos = cls_m.end()

        # Find end of the luabind module[...] statement starting near cls_m.start()
        bracket_start = text.find("[", cls_m.start())
        if bracket_start == -1:
            continue
        bracket_end = -1
        depth = 0
        for i in range(bracket_start, len(text)):
            if text[i] == "[":
                depth += 1
            elif text[i] == "]":
                depth -= 1
                if depth == 0:
                    bracket_end = i
                    break
        if bracket_end == -1:
            continue

        block = text[start_pos:bracket_end]
        scope_pos = block.find(".scope")

        for def_m in DEF_CALL_RE.finditer(block):
            method_name = def_m.group(1)
            rel_pos = def_m.start()
            is_scope = scope_pos != -1 and rel_pos > scope_pos

            # Extract full .def("name", <arg>) call
            call_open = text.find("(", cls_m.start() + rel_pos)
            if call_open == -1:
                continue
            call_close = find_matching_paren(text, call_open)
            if call_close == -1:
                continue
            inner = text[call_open + 1:call_close]
            comma_idx = inner.find(",")
            arg_str = inner[comma_idx + 1:] if comma_idx != -1 else ""

            sig = extract_signature_from_arg(arg_str)
            kind = "static" if (is_scope or lua_cls in {"utils", "CtrlrLuaUtils"}) else "instance"
            results.append((lua_cls, cpp_cls, kind, method_name, sig))

    return results


def render_cpp(classes_dict: dict) -> str:
    out = [
        '#include "CtrlrLuaApiLookup.h"',
        "",
        "CtrlrLuaApiLookup::CtrlrLuaApiLookup() {",
    ]
    for lua_cls in sorted(classes_dict.keys()):
        methods = classes_dict[lua_cls]["instance"]
        statics = classes_dict[lua_cls]["static"]
        out.append(f"    // --- {lua_cls} ---")
        out.append("    {")
        out.append("        ApiClass cls;")
        out.append(f'        cls.name = "{lua_cls}";')

        # Number overloads per method name sequentially (1, 2, ...)
        inst_counts = defaultdict(int)
        for name, sig in methods:
            inst_counts[name] += 1
            out.append(f'        cls.methods.push_back({{"{name}", "instance", "{sig}", {inst_counts[name]}}});')

        stat_counts = defaultdict(int)
        for name, sig in statics:
            stat_counts[name] += 1
            out.append(f'        cls.staticMethods.push_back({{"{name}", "static", "{sig}", {stat_counts[name]}}});')

        out.append("        classMap[cls.name] = cls;")
        out.append("    }")
        out.append("")

    out.append("}")
    return "\n".join(out) + "\n"


def main():
    source_root = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("Source")
    out_path = Path(sys.argv[2]) if len(sys.argv) > 2 else Path("CtrlrLuaApiLookup.generated.cpp")

    classes_dict = defaultdict(lambda: {"instance": [], "static": []})
    for cpp_file in sorted(source_root.rglob("*.cpp")):
        for lua_cls, _cpp_cls, kind, method_name, sig in parse_bindings_from_file(cpp_file):
            classes_dict[lua_cls][kind].append((method_name, sig))

    out_path.write_text(render_cpp(classes_dict), encoding="utf-8")
    print(f"Wrote {len(classes_dict)} classes to {out_path}")


if __name__ == "__main__":
    main()
