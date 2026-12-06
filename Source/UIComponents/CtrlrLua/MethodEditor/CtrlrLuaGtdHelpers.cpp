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

void emitCleanLine(juce::StringArray &outLines, const juce::String &line, int &consecutiveBlankLines,
				   int maxConsecutiveBlankLines) {
	const juce::String cleaned = line.trimEnd();

	if (cleaned.isEmpty()) {
		if (consecutiveBlankLines < maxConsecutiveBlankLines) {
			outLines.add({});
			++consecutiveBlankLines;
		}
		return;
	}

	consecutiveBlankLines = 0;
	outLines.add(cleaned);
}

bool isKeywordAt (const juce::String &s, int pos, const char *kw)
{
	const int len = (int) std::strlen (kw);
	if (pos < 0 || pos + len > s.length())
		return false;

	if (s.substring (pos, pos + len) != kw)
		return false;

	const juce::juce_wchar before = (pos > 0) ? s[pos - 1] : 0;
	const juce::juce_wchar after  = (pos + len < s.length()) ? s[pos + len] : 0;

	const bool beforeIdent = (before == '_') || juce::CharacterFunctions::isLetterOrDigit (before);
	const bool afterIdent  = (after == '_')  || juce::CharacterFunctions::isLetterOrDigit (after);

	return ! beforeIdent && ! afterIdent;
}

int findMatchingCloseParent (const juce::String &s, int openParentIndex)
{
	int depth = 0;
	bool inSingle = false;
	bool inDouble = false;

	for (int i = openParentIndex; i < s.length(); ++i)
	{
		const juce::juce_wchar c = s[i];
		const juce::juce_wchar next = (i + 1 < s.length()) ? s[i + 1] : 0;

		if (! inSingle && ! inDouble && c == '-' && next == '-')
			break;

		if (! inDouble && c == '\'')
			inSingle = ! inSingle;
		else if (! inSingle && c == '"')
			inDouble = ! inDouble;
		else if ((inSingle || inDouble) && c == '\\' && next != 0)
		{
			++i;
			continue;
		}
		else if (! inSingle && ! inDouble)
		{
			if (c == '(')
				++depth;
			else if (c == ')')
			{
				--depth;
				if (depth == 0)
					return i;
			}
		}
	}

	return -1;
}

// Splits a single line into separate lines at:
//   - function name(...)  -> break right after ')'
//   - then                 -> break right after 'then'
//   - else                 -> break before and after 'else'
//   - elseif ... then      -> break before 'elseif' and after 'then'
//   - end                  -> break before 'end' (and after 'end' if followed by more code)
void expandInlineLuaBlocks (const juce::String &line, juce::StringArray &outLines)
{
	const juce::String trimmed = line.trim();
	if (trimmed.isEmpty())
	{
		outLines.add ({});
		return;
	}

	// If there is a single-line table literal on this line, keep it intact for tryFormatTableLine
	// unless it contains inline control/function keywords outside strings.
	juce::String current;
	bool inSingle = false;
	bool inDouble = false;

	auto flushCurrent = [&]()
	{
		const juce::String t = current.trim();
		if (t.isNotEmpty())
			outLines.add (t);
		current.clear();
	};

	for (int i = 0; i < trimmed.length(); ++i)
	{
		const juce::juce_wchar c = trimmed[i];
		const juce::juce_wchar next = (i + 1 < trimmed.length()) ? trimmed[i + 1] : 0;

		if (! inSingle && ! inDouble && c == '-' && next == '-')
		{
			current += trimmed.substring (i);
			break;
		}

		if (! inDouble && c == '\'')
		{
			inSingle = ! inSingle;
			current += c;
			continue;
		}
		if (! inSingle && c == '"')
		{
			inDouble = ! inDouble;
			current += c;
			continue;
		}
		if ((inSingle || inDouble) && c == '\\' && next != 0)
		{
			current += c;
			current += next;
			++i;
			continue;
		}

		if (inSingle || inDouble)
		{
			current += c;
			continue;
		}

		// 1. "function ... (...)" -> break right after matching ')'
		if (isKeywordAt (trimmed, i, "function"))
		{
			const int openParen = trimmed.indexOfChar (i + 8, '(');
			if (openParen >= 0)
			{
				const int closeParen = findMatchingCloseParent (trimmed, openParen);
				if (closeParen > openParen)
				{
					current += trimmed.substring (i, closeParen + 1);
					flushCurrent();
					i = closeParen;
					continue;
				}
			}
		}

		// 2. "else" or "elseif" -> break before keyword
		if (isKeywordAt (trimmed, i, "elseif") || isKeywordAt (trimmed, i, "else"))
		{
			flushCurrent();
			current += trimmed[i];
			continue;
		}

		// 3. "then" -> include "then", then break after it
		if (isKeywordAt (trimmed, i, "then"))
		{
			current += "then";
			flushCurrent();
			i += 3; // loop increments by 1 -> moves past "then"
			continue;
		}

		// 4. "end" -> break before "end", emit "end", then break after it
		if (isKeywordAt (trimmed, i, "end"))
		{
			flushCurrent();
			outLines.add ("end");
			i += 2; // loop increments by 1 -> moves past "end"
			continue;
		}

		current += c;
	}

	flushCurrent();
}

bool splitTrailingInlineEnd (const juce::String &trimmedLine,
                             juce::String &beforeEndOut,
                             juce::String &endTokenOut)
{
	// Strip trailing -- line comment for scanning if needed, while preserving code
	int commentPos = -1;
	bool inSingle = false;
	bool inDouble = false;

	for (int i = 0; i < trimmedLine.length(); ++i)
	{
		const juce::juce_wchar c = trimmedLine[i];
		const juce::juce_wchar next = (i + 1 < trimmedLine.length()) ? trimmedLine[i + 1] : 0;

		if (! inSingle && ! inDouble && c == '-' && next == '-')
		{
			commentPos = i;
			break;
		}

		if (! inDouble && c == '\'')
			inSingle = ! inSingle;
		else if (! inSingle && c == '"')
			inDouble = ! inDouble;
		else if ((inSingle || inDouble) && c == '\\' && next != 0)
		{
			++i;
		}
	}

	const juce::String codePart = (commentPos >= 0 ? trimmedLine.substring (0, commentPos) : trimmedLine).trimEnd();
	const juce::String trailingComment = (commentPos >= 0 ? trimmedLine.substring (commentPos).trim() : juce::String());

	if (codePart.length() < 3 || ! codePart.endsWith ("end"))
		return false;

	const int endStart = codePart.length() - 3;
	const juce::juce_wchar charBeforeEnd = (endStart > 0) ? codePart[endStart - 1] : 0;

	// Ensure 'end' is a standalone keyword token, not part of an identifier (e.g. 'append')
	const bool isIdentChar = (charBeforeEnd == '_')
		|| juce::CharacterFunctions::isLetterOrDigit (charBeforeEnd);
	if (isIdentChar)
		return false;

	const juce::String beforeEnd = codePart.substring (0, endStart).trimEnd();
	if (beforeEnd.isEmpty())
		return false; // Already a standalone 'end' line

	beforeEndOut = beforeEnd;
	endTokenOut = trailingComment.isNotEmpty() ? ("end " + trailingComment) : juce::String ("end");
	return true;
}


void appendCharOutsideQuotesOrComment(const juce::String &source, juce::StringArray &collapsedLines) {
	juce::StringArray rawLines;
	rawLines.addLines(source);

	juce::String pending;
	int tableBraceDepth = 0;
	bool inSingle = false;
	bool inDouble = false;

	for (int i = 0; i < rawLines.size(); ++i) {
		const juce::String trimmed = rawLines[i].trim();

		if (tableBraceDepth == 0) {
			if (trimmed.isEmpty()) {
				collapsedLines.add({});
				continue;
			}

			pending = trimmed;
		} else {
			if (trimmed.isEmpty())
				continue;

			pending += " " + trimmed;
		}

		// Scan pending to see if table braces are balanced
		tableBraceDepth = 0;
		inSingle = false;
		inDouble = false;
		bool sawAnyBrace = false;

		for (int cIdx = 0; cIdx < pending.length(); ++cIdx) {
			const juce::juce_wchar c = pending[cIdx];
			const juce::juce_wchar next = (cIdx + 1 < pending.length()) ? pending[cIdx + 1] : 0;

			if (!inSingle && !inDouble && c == '-' && next == '-')
				break; // Rest of line is a comment

			if (!inDouble && c == '\'')
				inSingle = !inSingle;
			else if (!inSingle && c == '"')
				inDouble = !inDouble;
			else if ((inSingle || inDouble) && c == '\\' && next != 0) {
				++cIdx;
				continue;
			} else if (!inSingle && !inDouble) {
				if (c == '{') {
					sawAnyBrace = true;
					++tableBraceDepth;
				} else if (c == '}') {
					--tableBraceDepth;
				}
			}
		}

		if (tableBraceDepth <= 0) {
			tableBraceDepth = 0;
			collapsedLines.add(pending);
			pending.clear();
		} else if (!sawAnyBrace) {
			// Safety fallback if braces were unbalanced
			collapsedLines.add(pending);
			pending.clear();
			tableBraceDepth = 0;
		}
	}

	if (pending.isNotEmpty())
		collapsedLines.add(pending);
}

bool parseSingleLineTable (const juce::String &trimmedLine, LuaTableParts &out)
{
	const int openBrace = trimmedLine.indexOfChar ('{');
	if (openBrace < 0)
		return false;

	int braceDepth = 0;
	int parenDepth = 0;
	bool inSingle = false;
	bool inDouble = false;
	int closeBrace = -1;

	for (int i = openBrace; i < trimmedLine.length(); ++i)
	{
		const juce::juce_wchar c = trimmedLine[i];

		if (! inSingle && ! inDouble && c == '-' && i + 1 < trimmedLine.length() && trimmedLine[i + 1] == '-')
		{
			if (closeBrace < 0)
				return false; // Comment inside table before closing '}'
			break;
		}

		if (! inDouble && c == '\'')
			inSingle = ! inSingle;
		else if (! inSingle && c == '"')
			inDouble = ! inDouble;
		else if ((inSingle || inDouble) && c == '\\' && i + 1 < trimmedLine.length())
		{
			++i;
			continue;
		}
		else if (! inSingle && ! inDouble)
		{
			if (c == '{')
			{
				++braceDepth;
			}
			else if (c == '}')
			{
				--braceDepth;
				if (braceDepth == 0)
				{
					closeBrace = i;
					break;
				}
				if (braceDepth < 0)
					return false;
			}
			else if (c == '(')
			{
				++parenDepth;
			}
			else if (c == ')')
			{
				--parenDepth;
			}
		}
	}

	if (inSingle || inDouble || braceDepth != 0 || parenDepth != 0 || closeBrace <= openBrace)
		return false;

	out.prefix = trimmedLine.substring (0, openBrace).trimEnd();
	if (out.prefix.isNotEmpty())
		out.prefix += " ";

	out.suffix = trimmedLine.substring (closeBrace + 1).trim();
	// Ensure nothing unexpected like another '{' follows on the same line
	if (out.suffix.containsChar ('{'))
		return false;

	out.isTableLiteral = true;

	const juce::String inner = trimmedLine.substring (openBrace + 1, closeBrace);

	// Split inner items ONLY on top-level commas (braceDepth == 0 && parenDepth == 0)
	bool qSingle = false;
	bool qDouble = false;
	int innerBrace = 0;
	int innerParen = 0;
	int itemStart = 0;

	for (int i = 0; i <= inner.length(); ++i)
	{
		const bool atEnd = (i == inner.length());
		const juce::juce_wchar c = atEnd ? (juce::juce_wchar) ',' : inner[i];

		if (! atEnd)
		{
			if (! qDouble && c == '\'')
				qSingle = ! qSingle;
			else if (! qSingle && c == '"')
				qDouble = ! qDouble;
			else if ((qSingle || qDouble) && c == '\\' && i + 1 < inner.length())
			{
				++i;
				continue;
			}
			else if (! qSingle && ! qDouble)
			{
				if (c == '{') ++innerBrace;
				else if (c == '}') --innerBrace;
				else if (c == '(') ++innerParen;
				else if (c == ')') --innerParen;
			}
		}

		if (atEnd || (! qSingle && ! qDouble && innerBrace == 0 && innerParen == 0 && c == ','))
		{
			juce::String piece = inner.substring (itemStart, i).trim();
			if (piece.isNotEmpty())
				out.items.add (piece);
			itemStart = i + 1;
		}
	}

	return true;
}

juce::String formatSingleAssignmentSpaces (const juce::String &item)
{
	// Space around single '=' (not '==', '~=', '<=', '>=') outside quotes
	juce::String result;
	bool inSingle = false;
	bool inDouble = false;

	for (int i = 0; i < item.length(); ++i)
	{
		const juce::juce_wchar c = item[i];
		const juce::juce_wchar prev = (i > 0) ? item[i - 1] : 0;
		const juce::juce_wchar next = (i + 1 < item.length()) ? item[i + 1] : 0;

		if (! inDouble && c == '\'')
			inSingle = ! inSingle;
		else if (! inSingle && c == '"')
			inDouble = ! inDouble;
		else if ((inSingle || inDouble) && c == '\\' && i + 1 < item.length())
		{
			result += c;
			result += next;
			++i;
			continue;
		}

		if (! inSingle && ! inDouble && c == '=' && prev != '=' && prev != '~' && prev != '<' && prev != '>' && next != '=')
		{
			result = result.trimEnd() + " = ";
			while (i + 1 < item.length() && (item[i + 1] == ' ' || item[i + 1] == '\t'))
				++i;
			continue;
		}

		result += c;
	}

	return result.trim();
}
bool tryFormatTableLine(const juce::String &trimmed, int indentLevel, const juce::String &indentUnit,
						juce::StringArray &outLines, int maxInlineItems) {
	LuaTableParts table;
	if (!parseSingleLineTable(trimmed, table))
		return false;

	const int baseIndentWidth = indentLevel * 4;
	const int maxLineLength = 80;
	const int nestedMaxInlineItems = 1;

	juce::String prefix;
	for (int d = 0; d < indentLevel; ++d)
		prefix += indentUnit;

	juce::StringArray inlineItems;
	bool hasNestedTable = false;

	for (int idx = 0; idx < table.items.size(); ++idx) {
		const juce::String &rawItem = table.items[idx];
		if (rawItem.containsChar('{'))
			hasNestedTable = true;

		LuaTableParts subTable;
		if (parseSingleLineTable(rawItem, subTable)) {
			juce::StringArray subInline;
			for (int s = 0; s < subTable.items.size(); ++s)
				subInline.add(formatSingleAssignmentSpaces(subTable.items[s]));

			inlineItems.add(subTable.prefix + "{" + subInline.joinIntoString(", ") + "}" +
							(subTable.suffix.isNotEmpty() ? (" " + subTable.suffix) : juce::String()));
		} else {
			inlineItems.add(formatSingleAssignmentSpaces(rawItem));
		}
	}

	const juce::String inlineCandidate = table.prefix + "{" + inlineItems.joinIntoString(", ") + "}" +
										 (table.suffix.isNotEmpty() ? (" " + table.suffix) : juce::String());

	const bool exceedsWidth = (baseIndentWidth + inlineCandidate.length()) > maxLineLength;
	const bool exceedsCount = inlineItems.size() > maxInlineItems;

	if (!exceedsWidth && !exceedsCount && !hasNestedTable) {
		outLines.add(prefix + inlineCandidate);
		return true;
	}

	const juce::String childPrefix = prefix + indentUnit;
	outLines.add(prefix + table.prefix + "{");

	for (int idx = 0; idx < table.items.size(); ++idx) {
		const bool isLast = (idx == table.items.size() - 1);
		const juce::String comma = isLast ? "" : ",";

		juce::StringArray subLines;
		// Nested tables use nestedMaxInlineItems (2) instead of the outer threshold (10)
		if (tryFormatTableLine(table.items[idx], indentLevel + 1, indentUnit, subLines, nestedMaxInlineItems)) {
			if (comma.isNotEmpty() && subLines.size() > 0)
				subLines.set(subLines.size() - 1, subLines[subLines.size() - 1] + comma);

			outLines.addArray(subLines);
		} else {
			outLines.add(childPrefix + formatSingleAssignmentSpaces(table.items[idx]) + comma);
		}
	}

	outLines.add(prefix + "}" + (table.suffix.isNotEmpty() ? (" " + table.suffix) : juce::String()));
	return true;
}

bool startsWithKeyword (const juce::String &trimmed, const juce::String &kw)
{
	if (! trimmed.startsWith (kw))
		return false;

	if (trimmed.length() == kw.length())
		return true;

	const juce::juce_wchar next = trimmed[kw.length()];
	return ! (juce::CharacterFunctions::isLetterOrDigit (next) || next == '_');
}

juce::String stripLuaLineForIndentCheck (const juce::String &rawLine)
{
	juce::String out;
	bool inSingle = false;
	bool inDouble = false;

	const int len = rawLine.length();
	for (int i = 0; i < len; ++i)
	{
		const juce::juce_wchar c = rawLine[i];

		if (! inSingle && ! inDouble && c == '-' && i + 1 < len && rawLine[i + 1] == '-')
		{
			// Check for long comment --[[ ... ]]
			if (i + 3 < len && rawLine[i + 2] == '[' && rawLine[i + 3] == '[')
			{
				const int closeIdx = rawLine.indexOf (i + 4, "]]");
				if (closeIdx >= 0)
				{
					i = closeIdx + 1;
					continue;
				}
			}
			break; // Rest of line is a line comment
		}

		if (! inDouble && c == '\'')
			inSingle = ! inSingle;
		else if (! inSingle && c == '"')
			inDouble = ! inDouble;
		else if ((inSingle || inDouble) && c == '\\' && i + 1 < len)
		{
			++i; // Skip escaped character inside string
			continue;
		}

		if (! inSingle && ! inDouble)
			out += c;
	}

	return out.trim();
}

int countBlockOpeners (const juce::String &codePart)
{
	// Split roughly by whitespace/tokens while ignoring strings already stripped
	juce::StringArray tokens;
	tokens.addTokens (codePart, " \t(){},;=", "");
	tokens.removeEmptyStrings();

	int delta = 0;
	for (int i = 0; i < tokens.size(); ++i)
	{
		const juce::String &t = tokens[i];
		if (t == "function" || t == "then" || t == "do" || t == "repeat")
		{
			// Note: "function" inside "local x = function()" or "function foo()" both open a block
			++delta;
		}
		else if (t == "end")
		{
			// Inline "function() ... end" on the same line cancels out
			--delta;
		}
	}

	return delta;
}

juce::String beautifyLuaSource (const juce::String &source, const juce::String &indentUnit)
{
	juce::StringArray collapsedLines;
	appendCharOutsideQuotesOrComment (source, collapsedLines);

	juce::StringArray lines;
	for (int i = 0; i < collapsedLines.size(); ++i)
		expandInlineLuaBlocks (collapsedLines[i], lines);

	int indentLevel = 0;
	int consecutiveBlankLines = 0;
	const int maxConsecutiveBlankLines = 1; // Set to 2 if you allow up to 2 blank lines

	juce::StringArray formattedLines;
	formattedLines.ensureStorageAllocated (lines.size());

	for (int i = 0; i < lines.size(); ++i)
	{
		const juce::String trimmed = lines[i].trim();
		if (trimmed.isEmpty())
		{
			emitCleanLine (formattedLines, {}, consecutiveBlankLines, maxConsecutiveBlankLines);
			continue;
		}

		const juce::String codeOnly = stripLuaLineForIndentCheck (trimmed);

		// Dedent before closing / mid-block keywords on this line
		if (startsWithKeyword (codeOnly, "end")
			|| startsWithKeyword (codeOnly, "until")
			|| startsWithKeyword (codeOnly, "else")
			|| startsWithKeyword (codeOnly, "elseif"))
		{
			indentLevel = juce::jmax (0, indentLevel - 1);
		}

		juce::String prefix;
		for (int d = 0; d < indentLevel; ++d)
			prefix += indentUnit;

		// Capture table lines in a temporary array so each emitted line gets cleaned
		juce::StringArray tableLines;
		if (tryFormatTableLine (trimmed, indentLevel, indentUnit, tableLines))
		{
			for (int t = 0; t < tableLines.size(); ++t)
				emitCleanLine (formattedLines, tableLines[t], consecutiveBlankLines, maxConsecutiveBlankLines);
			continue;
		}

		emitCleanLine (formattedLines, prefix + trimmed, consecutiveBlankLines, maxConsecutiveBlankLines);

		// Adjust indent after this line
		if (startsWithKeyword (codeOnly, "else") || startsWithKeyword (codeOnly, "elseif"))
		{
			++indentLevel;
		}
		else
		{
			// Count openers/closers in codeOnly (excluding leading else/elseif already handled)
			juce::String scanPart = codeOnly;
			if (startsWithKeyword (scanPart, "elseif"))
				scanPart = scanPart.fromFirstOccurrenceOf ("then", false, false);

			indentLevel = juce::jmax (0, indentLevel + countBlockOpeners (scanPart));
		}
	}

	return formattedLines.joinIntoString ("\n").trimEnd();
}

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