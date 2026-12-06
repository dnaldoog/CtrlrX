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



void jumpEditorToLine(juce::CodeEditorComponent *editor, juce::CodeDocument &doc, int oneBasedLine) {
	if (editor == nullptr)
		return;

	const int numLines = juce::jmax(1, doc.getNumLines());
	const int targetLineIdx = juce::jlimit(0, numLines - 1, oneBasedLine - 1);

	const juce::CodeDocument::Position lineStart(doc, targetLineIdx, 0);
	editor->moveCaretTo(lineStart, false);
	editor->scrollToLine(targetLineIdx);
	editor->scrollToKeepCaretOnScreen();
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

bool reregisterAndJumpAcrossMethods(CtrlrLuaMethodEditor &owner, const CtrlrLuaMethod *currentMethod,
									juce::ValueTree entry, const juce::String &symbol, int &targetLine) {
	CtrlrLuaMethodManager &methodMgr = owner.getMethodManager();

	for (int i = 0; i < methodMgr.getNumMethods(); ++i) {
		CtrlrLuaMethod *candidate = methodMgr.getMethodByIndex(i);
		if (candidate == nullptr || candidate == currentMethod)
			continue;

		int foundLine = -1;
		juce::String matchedSnippet;

		if (CtrlrLuaMethodCodeEditor *openEd = candidate->getCodeEditor()) {
			const juce::CodeDocument &doc = openEd->getCodeDocument();
			foundLine = findDefinitionLineInDocument(doc, symbol, 1);
			if (foundLine > 0)
				matchedSnippet = doc.getLine(foundLine - 1).trim();
		} else {
			// Replace getCode() with your CtrlrLuaMethod text accessor if named differently
			const juce::String rawCode = candidate->getCode();
			foundLine = findDefinitionLineInText(rawCode, symbol);
			if (foundLine > 0) {
				juce::StringArray lines;
				lines.addLines(rawCode);
				matchedSnippet = lines[foundLine - 1].trim();
			}
		}

		if (foundLine > 0) {
			targetLine = foundLine;
			entry.setProperty("method", candidate->getName(), nullptr);
			entry.setProperty("line", targetLine, nullptr);
			if (matchedSnippet.isNotEmpty())
				entry.setProperty("snippet", matchedSnippet, nullptr);

			CtrlrLuaMethodCodeEditor *targetCodeEditor = owner.openAndFocusMethodEditor(candidate->getName());
			if (targetCodeEditor != nullptr) {
				jumpEditorToLine(targetCodeEditor->getCodeComponent(), targetCodeEditor->getCodeDocument(), targetLine);
				return true;
			}
		}
	}

	return false;
}

juce::ValueTree findFunctionEntry(const juce::ValueTree &registryOrParent, const juce::String &symbol) {
	juce::ValueTree registry = registryOrParent.hasType("LUA_FUNCTION_REGISTRY")
								   ? registryOrParent
								   : registryOrParent.getChildWithName("LUA_FUNCTION_REGISTRY");

	if (!registry.isValid())
		return {};

	for (int i = 0; i < registry.getNumChildren(); ++i) {
		const juce::ValueTree child = registry.getChild(i);
		if (child.hasType("FUNCTION") && child.getProperty("name").toString() == symbol) {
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

juce::ValueTree findOrCreateFunctionRegistry(juce::ValueTree parentTree) {
	if (!parentTree.isValid())
		return {};

	juce::ValueTree registry = parentTree.getChildWithName("LUA_FUNCTION_REGISTRY");
	if (!registry.isValid()) {
		registry = juce::ValueTree("LUA_FUNCTION_REGISTRY");
		parentTree.appendChild(registry, nullptr);
	}
	DBG("Function registry found or created: " + registry.toXmlString());
	return registry;
}

} // namespace