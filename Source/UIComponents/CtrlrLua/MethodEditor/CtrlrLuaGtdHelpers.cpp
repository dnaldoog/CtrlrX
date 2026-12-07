/*
  ==============================================================================

    CtrlrLuaGtdHelpers.cpp
    Created: 6 Dec 2026 10:20:22am
    Author:  zan64

  ==============================================================================
*/
#include "stdafx.h"
#include "CtrlrLuaGtdHelpers.h"
#include "CtrlrInlineUtilitiesGUI.h"
#include "CtrlrLuaMethodEditor.h"

namespace gtd{

    bool isSymbolChar (juce::juce_wchar c) noexcept
    {
        return juce::CharacterFunctions::isLetterOrDigit (c) || c == '_';
    }

    bool containsWholeSymbolAtLine (const juce::String &lineText,
                                    const juce::String &symbol,
                                    int *outColOffset = nullptr)
    {
        if (symbol.isEmpty() || lineText.isEmpty())
            return false;

        int searchFrom = 0;
        while ((searchFrom = lineText.indexOf (searchFrom, symbol)) >= 0)
        {
            const bool startOk = (searchFrom == 0) || ! isSymbolChar (lineText[searchFrom - 1]);
            const int endIdx = searchFrom + symbol.length();
            const bool endOk = (endIdx >= lineText.length()) || ! isSymbolChar (lineText[endIdx]);

            if (startOk && endOk)
            {
                if (outColOffset != nullptr)
                    *outColOffset = searchFrom;
                return true;
            }

            searchFrom = endIdx;
        }

        return false;
    }

    juce::ValueTree findGtdSymbolEntry (const juce::ValueTree &panelTree,
                                        const juce::String &symbolName)
    {
        if (! panelTree.isValid() || symbolName.isEmpty())
            return {};

        const juce::ValueTree gtdRoot = panelTree.getChildWithName (Ids::luaRegisteredGtdSymbols);
        if (! gtdRoot.isValid())
            return {};

        for (int i = 0; i < gtdRoot.getNumChildren(); ++i)
        {
            const juce::ValueTree child = gtdRoot.getChild (i);
            if (child.getProperty (Ids::luaGtdName).toString().trim() == symbolName)
                return child;
        }

        return {};
    }
/*
GtdTargetLocation findGtdTargetLocation (const juce::ValueTree &panelTree,
                                         const juce::String &symbolName,
                                         const juce::CodeDocument &fallbackDoc,
                                         const juce::String &fallbackFile)
{
    GtdTargetLocation result;
    const juce::String trimmedSymbol = symbolName.trim();
    if (trimmedSymbol.isEmpty())
        return result;

    const juce::ValueTree entry = findGtdSymbolEntry (panelTree, trimmedSymbol);

    const juce::String storedFile = entry.isValid()
                                      ? entry.getProperty (Ids::luaGtdFile, fallbackFile).toString().trim()
                                      : fallbackFile.trim();
    const int storedPos           = entry.isValid()
                                      ? static_cast<int> (entry.getProperty (Ids::luaGtdPosition, -1))
                                      : -1;
    const int storedLine          = entry.isValid()
                                      ? static_cast<int> (entry.getProperty (Ids::luaGtdLine, -1))
                                      : -1;

    // Resolve target CodeDocument here if storedFile maps to a specific method/file;
    // fall back to fallbackDoc when storedFile is empty or matches the current document.
    const juce::CodeDocument &targetDoc = fallbackDoc;
    result.filePath = storedFile;

    const int numLines = targetDoc.getNumLines();
    const int numChars = targetDoc.getNumCharacters();

    // 1. Check luaGtdPosition first
    if (storedPos >= 0 && storedPos < numChars)
    {
        juce::CodeDocument::Position docPos (targetDoc, 0, storedPos);
        const int lineIdx = docPos.getLineNumber();
        if (lineIdx >= 0 && lineIdx < numLines)
        {
            const juce::String lineText = targetDoc.getLine (lineIdx);
            const int colIdx = docPos.getIndexInLine();
            const int windowStart = juce::jmax (0, colIdx - trimmedSymbol.length());
            const int windowLen   = juce::jmin (lineText.length() - windowStart,
                                                trimmedSymbol.length() * 2 + 2);

            if (windowLen > 0 && containsWholeSymbolAtLine (lineText.substring (windowStart, windowStart + windowLen), trimmedSymbol))
            {
                result.found = true;
                result.lineNumber = lineIdx + 1;
                result.charPosition = storedPos;
                return result;
            }
        }
    }

    // 2. Check luaGtdLine next (1-based line number)
    if (storedLine >= 1 && storedLine <= numLines)
    {
        const int lineIdx = storedLine - 1;
        int colInLine = -1;
        if (containsWholeSymbolAtLine (targetDoc.getLine (lineIdx), trimmedSymbol, &colInLine))
        {
            result.found = true;
            result.lineNumber = storedLine;
            result.charPosition = (colInLine >= 0)
                                    ? (juce::CodeDocument::Position (targetDoc, lineIdx, colInLine).getPosition())
                                    : storedPos;
            return result;
        }
    }

    // 3. Fallback: scan Lua lines in targetDoc
    for (int i = 0; i < numLines; ++i)
    {
        int colInLine = -1;
        if (containsWholeSymbolAtLine (targetDoc.getLine (i), trimmedSymbol, &colInLine))
        {
            result.found = true;
            result.lineNumber = i + 1;
            result.charPosition = (colInLine >= 0)
                                    ? (juce::CodeDocument::Position (targetDoc, i, colInLine).getPosition())
                                    : -1;
            return result;
        }
    }

    return result;
}
*/
void jumpEditorToLine(juce::CodeEditorComponent *editor, juce::CodeDocument &doc, int oneBasedLine) {
	if (editor == nullptr)
		return;

	const int numLines = doc.getNumLines();
	if (numLines <= 0)
		return;

	const int targetLineIdx = juce::jlimit(0, numLines - 1, oneBasedLine - 1);

	const juce::CodeDocument::Position lineStart(doc, targetLineIdx, 0);
	editor->moveCaretTo(lineStart, false);
	editor->scrollToLine(targetLineIdx);
	editor->scrollToKeepCaretOnScreen();

	if (editor->isShowing())
		editor->grabKeyboardFocus();
}

// Returns function name if `line` defines a function, or empty String if not.
// If `targetSymbol` is non-empty, only matches when the defined name equals `targetSymbol`.
juce::String matchFunctionDefinitionOnLine(const juce::String &rawLine, const juce::String &targetSymbol = {}) {
	juce::String line = rawLine.trim();
	if (line.isEmpty() || line.startsWith("--"))
		return {};

	// Strip trailing inline comment if not inside quotes (simple guard)
	const int commentIdx = line.indexOf("--");
	if (commentIdx >= 0)
		line = line.substring(0, commentIdx).trimEnd();

	// Optional leading "local"
	if (line.startsWith("local "))
		line = line.fromFirstOccurrenceOf("local ", false, false).trimStart();

	// Case A: function <name>(...) or function <a.b>(...)
	if (line.startsWith("function ") || line.startsWith("function\t")) {
		juce::String rest = line.substring(8).trimStart();
		const int parenIdx = rest.indexOfChar('(');
		if (parenIdx > 0) {
			juce::String lhs = rest.substring(0, parenIdx).trim();
			// Handle table.func or table:func by taking the final identifier
			const int sepIdx = juce::jmax(lhs.lastIndexOfChar('.'), lhs.lastIndexOfChar(':'));
			const juce::String fnName = (sepIdx >= 0 ? lhs.substring(sepIdx + 1) : lhs).trim();

			if (fnName.isNotEmpty() && (targetSymbol.isEmpty() || fnName == targetSymbol))
				return fnName;
		}
	}

	// Case B: <name> = function(...)
	const int eqIdx = line.indexOfChar('=');
	if (eqIdx > 0) {
		juce::String lhs = line.substring(0, eqIdx).trim();
		juce::String rhs = line.substring(eqIdx + 1).trimStart();

		if (rhs.startsWith("function")) {
			const int sepIdx = juce::jmax(lhs.lastIndexOfChar('.'), lhs.lastIndexOfChar(':'));
			const juce::String fnName = (sepIdx >= 0 ? lhs.substring(sepIdx + 1) : lhs).trim();

			if (fnName.isNotEmpty() && (targetSymbol.isEmpty() || fnName == targetSymbol))
				return fnName;
		}
	}

	return {};
}

int findDefinitionLineInText(const juce::String &codeText, const juce::String &symbol) {
	if (codeText.isEmpty() || symbol.isEmpty())
		return -1;

	juce::StringArray lines;
	lines.addLines(codeText);

	for (int i = 0; i < lines.size(); ++i) {
		if (matchFunctionDefinitionOnLine(lines[i], symbol).isNotEmpty())
			return i + 1; // 1-based line number
	}

	return -1;
}

static juce::ValueTree findChildRecursive(const juce::ValueTree &parent, const juce::Identifier &type) {
	for (int i = 0; i < parent.getNumChildren(); ++i) {
		const juce::ValueTree child = parent.getChild(i);
		if (child.hasType(type))
			return child;

		const juce::ValueTree found = findChildRecursive(child, type);
		if (found.isValid())
			return found;
	}
	return {};
}

int findDefinitionLineInDocument (const juce::CodeDocument &doc,
                                  const juce::String &symbol,
                                  int preferredOneBasedLine)
{
    const int numLines = doc.getNumLines();
    if (numLines <= 0 || symbol.isEmpty())
        return -1;

    const int preferredIdx = juce::jlimit (0, numLines - 1, preferredOneBasedLine - 1);

    if (matchFunctionDefinitionOnLine (doc.getLine (preferredIdx), symbol).isNotEmpty())
        return preferredIdx + 1;

    for (int offset = 1; offset < numLines; ++offset)
    {
        const int below = preferredIdx + offset;
        if (below < numLines && matchFunctionDefinitionOnLine (doc.getLine (below), symbol).isNotEmpty())
            return below + 1;

        const int above = preferredIdx - offset;
        if (above >= 0 && matchFunctionDefinitionOnLine (doc.getLine (above), symbol).isNotEmpty())
            return above + 1;
    }

    return -1;
}

namespace {
struct MethodMatch {
		int line = -1;
		juce::String snippet;
};

MethodMatch findSymbolInMethod(CtrlrLuaMethod &method, const juce::String &symbol) {
	MethodMatch match;

	if (CtrlrLuaMethodCodeEditor *openEditor = method.getCodeEditor()) {
		const juce::CodeDocument &doc = openEditor->getCodeDocument();
		match.line = findDefinitionLineInDocument(doc, symbol, 1);

		if (match.line > 0 && match.line <= doc.getNumLines())
			match.snippet = doc.getLine(match.line - 1).trim();

		return match;
	}

	// Replace getCode() with your CtrlrLuaMethod text accessor if named differently
	const juce::String rawCode = method.getCode();
	match.line = findDefinitionLineInText(rawCode, symbol);

	if (match.line > 0) {
		juce::StringArray lines;
		lines.addLines(rawCode);

		if (match.line <= lines.size())
			match.snippet = lines[match.line - 1].trim();
	}

	return match;
}

void updateRegistryEntry(juce::ValueTree &entry, const juce::String &methodName, int lineNumber,
						 const juce::String &snippet) {
	if (!entry.isValid())
		return;

	entry.setProperty("method", methodName, nullptr);
	entry.setProperty("line", lineNumber, nullptr);

	if (snippet.isNotEmpty())
		entry.setProperty("snippet", snippet, nullptr);
}
} // namespace

bool reregisterAndJumpAcrossMethods(CtrlrLuaMethodEditor &owner, const CtrlrLuaMethod *currentMethod,
									juce::ValueTree entry, const juce::String &symbol, int &targetLine) {
	CtrlrLuaMethodManager &methodMgr = owner.getMethodManager();

	for (int i = 0; i < methodMgr.getNumMethods(); ++i) {
		CtrlrLuaMethod *candidate = methodMgr.getMethodByIndex(i);
		if (candidate == nullptr || candidate == currentMethod)
			continue;

		const MethodMatch match = findSymbolInMethod(*candidate, symbol);
		if (match.line <= 0)
			continue;

		targetLine = match.line;
		updateRegistryEntry(entry, candidate->getName(), targetLine, match.snippet);

		if (CtrlrLuaMethodCodeEditor *targetCodeEditor = owner.openAndFocusMethodEditor(candidate->getName())) {
			jumpEditorToLine(targetCodeEditor->getCodeComponent(), targetCodeEditor->getCodeDocument(), targetLine);
			return true;
		}
	}

	return false;
}

juce::ValueTree findFunctionEntry(const juce::ValueTree &registryOrParent, const juce::String &symbol) {
	juce::ValueTree registry = registryOrParent.hasType("lua_function_registry")
								   ? registryOrParent
								   : registryOrParent.getChildWithName("lua_function_registry");

	if (!registry.isValid())
		return {};

	for (int i = 0; i < registry.getNumChildren(); ++i) {
		const juce::ValueTree child = registry.getChild(i);
		if (child.hasType("regfunc") && child.getProperty("name").toString() == symbol) {
			DBG("Found function entry for symbol: " + symbol + " at index: " + juce::String(i));
			return child;
		}
	}
	return {};
}

bool isIdentifierChar(juce::juce_wchar ch) {
	return juce::CharacterFunctions::isLetterOrDigit(ch) || ch == '_';
}

juce::String extractIdentifierAt(const juce::String &text, int index) {
	if (text.isEmpty() || index < 0 || index >= text.length())
		return {};

	if (!isIdentifierChar(text[index])) {
		if (index > 0 && isIdentifierChar(text[index - 1]))
			--index;
		else
			return {};
	}

	int start = index;
	while (start > 0 && isIdentifierChar(text[start - 1]))
		--start;

	int end = index;
	while (end < text.length() && isIdentifierChar(text[end]))
		++end;

	return text.substring(start, end);
}

void syncEntryLineIfFound (juce::ValueTree entry,
                           const juce::CodeDocument &doc,
                           const juce::String &symbol,
                           int &lineNumber)
{
    const int foundLine = findDefinitionLineInDocument (doc, symbol, lineNumber);
    if (foundLine <= 0)
        return;

    if (foundLine != lineNumber)
    {
        lineNumber = foundLine;
        entry.setProperty ("line", lineNumber, nullptr);
        entry.setProperty ("snippet", doc.getLine (lineNumber - 1).trim(), nullptr);
    }
}

juce::ValueTree findOrCreateFunctionRegistry(const juce::ValueTree &panelTree) {
	if (!panelTree.isValid())
		return {};

	// 1. Reuse an existing registry anywhere in the panel tree first
	if (const juce::ValueTree existing = findChildRecursive(panelTree, "lua_function_registry"); existing.isValid())
		return existing;

	// 2. Otherwise locate (or create) uiChildWindowContentState under LuaMethodEditor
	const juce::ValueTree windowManager = findChildRecursive(panelTree, "uiWindowManager");
	if (!windowManager.isValid())
		return {};

	for (int i = 0; i < windowManager.getNumChildren(); ++i) {
		juce::ValueTree childWindow = windowManager.getChild(i);
		if (childWindow.hasType("uiChildWindow") &&
			childWindow.getProperty("uiChildWindowName").toString() == "LuaMethodEditor") {
			juce::ValueTree contentState = childWindow.getChildWithName("uiChildWindowContentState");
			if (!contentState.isValid()) {
				contentState = juce::ValueTree("uiChildWindowContentState");
				childWindow.addChild(contentState, -1, nullptr);
			}

			juce::ValueTree registry = contentState.getChildWithName("lua_function_registry");
			if (!registry.isValid()) {
				registry = juce::ValueTree("lua_function_registry");
				contentState.addChild(registry, -1, nullptr);
			}

			return registry;
		}
	}

	return {};
}

juce::ValueTree findLuaFunctionRegistry(const juce::ValueTree &panelTree) {
	if (!panelTree.isValid())
		return {};

	juce::ValueTree windowManager = panelTree.getChildWithName("uiWindowManager");
	if (!windowManager.isValid())
		return {};

	for (int i = 0; i < windowManager.getNumChildren(); ++i) {
		juce::ValueTree childWindow = windowManager.getChild(i);
		if (childWindow.hasType("uiChildWindow") &&
			childWindow.getProperty("uiChildWindowName").toString() == "LuaMethodEditor") {
			juce::ValueTree contentState = childWindow.getChildWithName("uiChildWindowContentState");
			if (contentState.isValid()) {
				juce::ValueTree registry = contentState.getChildWithName("lua_function_registry");
				if (registry.isValid())
					return registry;
			}
		}
	}

	return {};
}
} // namespace