import re
import sys
from collections import Counter, defaultdict
from difflib import SequenceMatcher
from pathlib import Path

# Matches lines like:
# cls.methods.push_back({"showAt", "instance", "(Rectangle<int>, String, int, bool, bool)", 1});
ENTRY_RE = re.compile(
    r'\b(methods|staticMethods)\.push_back\(\s*\{\s*"([^"]+)"\s*,\s*"([^"]+)"\s*,\s*"([^"]*)"\s*,\s*(\d+)\s*\}\s*\)'
)

CLASS_RE = re.compile(r'\bcls\.name\s*=\s*"([^"]+)"')

# Matches Luabind bindings like:
#   .def("showAt", ...)
#   def("fromLuaString", ...)
#   .def_readonly("foo", ...)
BIND_RE = re.compile(
    r'\b(?:\.def|def|def_readonly|def_readwrite)\s*\(\s*"([^"]+)"'
)

WRAP_FUNC_RE = re.compile(r'\bvoid\s+(?:([A-Za-z0-9_]+)::)?wrapForLua\s*\(')
LUABIND_CLASS_RE = re.compile(r'\bclass_<\s*([A-Za-z0-9_]+)')


def balance_parens(sig: str) -> tuple[str, bool]:
    """Balance unclosed '(' at the end if needed; return (fixed_sig, changed)."""
    depth = 0
    for ch in sig:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
            if depth < 0:
                return sig, False

    if depth > 0:
        return sig + (")" * depth), True
    return sig, False


def normalize_class_name(name: str) -> str:
    """Normalize Ctrlr Lua wrapper class names like LMemoryBlock or LBubbleMessageComponent."""
    if len(name) > 1 and name.startswith("L") and name[1].isupper():
        return name[1:]
    return name


def parse_lookup(cpp_path: Path):
    current_class = "<unknown>"
    entries = []

    for line_no, line in enumerate(cpp_path.read_text(encoding="utf-8", errors="replace").splitlines(), start=1):
        class_match = CLASS_RE.search(line)
        if class_match:
            current_class = class_match.group(1)

        m = ENTRY_RE.search(line)
        if m:
            bucket, name, kind, sig, idx = m.groups()
            entries.append({
                "line": line_no,
                "class": current_class,
                "bucket": bucket,
                "name": name,
                "kind": kind,
                "sig": sig,
                "idx": int(idx),
                "raw": line.strip(),
            })

    return entries


def scan_wrap_for_lua(source_root: Path):
    """Scan C++ files containing wrapForLua and count bindings per class and method name."""
    bindings_by_class = defaultdict(Counter)
    bindings_all = Counter()
    locations = defaultdict(list)

    for cpp_file in sorted(source_root.rglob("*.cpp")):
        text = cpp_file.read_text(encoding="utf-8", errors="replace")
        if "wrapForLua" not in text:
            continue

        lines = text.splitlines()
        current_class = None

        for line_no, line in enumerate(lines, start=1):
            wrap_m = WRAP_FUNC_RE.search(line)
            if wrap_m and wrap_m.group(1):
                current_class = normalize_class_name(wrap_m.group(1))

            cls_m = LUABIND_CLASS_RE.search(line)
            if cls_m:
                current_class = normalize_class_name(cls_m.group(1))

            for bind_m in BIND_RE.finditer(line):
                method_name = bind_m.group(1)
                bindings_all[method_name] += 1
                target_cls = current_class or "<unattributed>"
                bindings_by_class[target_cls][method_name] += 1
                locations[(target_cls, method_name)].append(f"{cpp_file}:{line_no}")

    return bindings_by_class, bindings_all, locations


def main():
    lookup_path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("Source/UIComponents/CtrlrLua/MethodEditor/CtrlrLuaApiLookup.cpp")
    source_root = Path(sys.argv[2]) if len(sys.argv) > 2 else Path("Source")

    if not lookup_path.exists():
        print(f"Lookup file not found: {lookup_path}")
        sys.exit(1)
    if not source_root.exists():
        print(f"Source directory not found: {source_root}")
        sys.exit(1)

    entries = parse_lookup(lookup_path)
    bindings_by_class, bindings_all, locations = scan_wrap_for_lua(source_root)

    print(f"Parsed {len(entries)} entries from {lookup_path}")
    print(f"Scanned wrapForLua bindings under {source_root} ({sum(bindings_all.values())} total bindings)\n")

    # 1. Unbalanced / malformed parentheses report
    print("=== 1. PARENTHESES CHECK ===")
    paren_issues = 0
    for e in entries:
        fixed_sig, changed = balance_parens(e["sig"])
        depth = e["sig"].count("(") - e["sig"].count(")")
        if depth != 0 or (e["sig"].endswith("()") and e["sig"].count("(") > 1):
            paren_issues += 1
            suggestion = f' -> suggested: "{fixed_sig}"' if changed else " -> check manually (extra ')' or malformed)"
            print(f'Line {e["line"]} [{e["class"]}.{e["name"]} #{e["idx"]}]: "{e["sig"]}"{suggestion}')
    if paren_issues == 0:
        print("No unbalanced parentheses found.")

    # 2. Repeated names within same class in CtrlrAPILookup.cpp
    print("\n=== 2. REPEATED NAMES IN API LOOKUP ===")
    grouped = defaultdict(list)
    for e in entries:
        grouped[(e["class"], e["bucket"], e["name"])].append(e)

    repeated_groups = 0
    for (cls_name, bucket, name), group in sorted(grouped.items()):
        if len(group) > 1:
            repeated_groups += 1
            sigs = [g["sig"] for g in group]
            tag = "IDENTICAL SIGS" if len(set(sigs)) == 1 else "VARIANTS/OVERLOADS"
            print(f"\n{cls_name}.{name} ({bucket}) — {len(group)} lookup entries [{tag}]:")
            for g in group:
                print(f'  L{g["line"]} [#{g["idx"]}]: "{g["sig"]}"')
    if repeated_groups == 0:
        print("No repeated method/function names found.")

    # 3. Binding count comparison (wrapForLua vs CtrlrAPILookup.cpp)
    print("\n=== 3. BINDING COUNT MISMATCHES (wrapForLua vs API LOOKUP) ===")
    lookup_counts = Counter((e["class"], e["name"]) for e in entries)
    all_pairs = sorted(set(lookup_counts.keys()) | set(
        (cls_name, m_name)
        for cls_name, counter in bindings_by_class.items()
        for m_name in counter.keys()
    ))

    mismatches = 0
    for cls_name, m_name in all_pairs:
        api_cnt = lookup_counts.get((cls_name, m_name), 0)
        wrap_cnt = bindings_by_class.get(cls_name, Counter()).get(m_name, 0)

        # Fallback if class attribution in wrapForLua was unattributed or slightly differently named
        fallback_used = False
        if wrap_cnt == 0 and cls_name not in ("utils", "CtrlrLuaUtils"):
            wrap_cnt = bindings_all.get(m_name, 0)
            fallback_used = wrap_cnt > 0

        if api_cnt != wrap_cnt:
            mismatches += 1
            note = " (matched across all wrapForLua files by method name)" if fallback_used else ""
            print(f"  {cls_name}.{m_name}: api_lookup={api_cnt}, wrapForLua={wrap_cnt}{note}")
            for loc in locations.get((cls_name, m_name), []):
                print(f"    bound at {loc}")

    if mismatches == 0:
        print("No binding count mismatches detected.")

    # 4. Similar signatures across different names in the same class
    print("\n=== 4. SIMILAR SIGNATURES IN SAME CLASS (DIFFERENT NAMES) ===")
    by_class = defaultdict(list)
    for e in entries:
        by_class[e["class"]].append(e)

    sim_count = 0
    for cls_name, group in sorted(by_class.items()):
        for i in range(len(group)):
            for j in range(i + 1, len(group)):
                a, b = group[i], group[j]
                if a["name"] == b["name"]:
                    continue
                if len(a["sig"]) >= 6 and len(b["sig"]) >= 6:
                    ratio = SequenceMatcher(None, a["sig"], b["sig"]).ratio()
                    if ratio >= 0.85:
                        sim_count += 1
                        print(
                            f'  [{cls_name}] {a["name"]} (L{a["line"]}: "{a["sig"]}") '
                            f'~ {b["name"]} (L{b["line"]}: "{b["sig"]}") [sim={ratio:.2f}]'
                        )
    if sim_count == 0:
        print("No high-similarity cross-name signatures found.")


if __name__ == "__main__":
    main()
