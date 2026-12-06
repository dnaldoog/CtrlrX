/*
  ==============================================================================

    CtrlrLuaTidy.cpp
    Created: 6 Dec 2026 5:04:42pm
    Author:  zan64

  ==============================================================================
*/

#include "stdafx.h"
#include "CtrlrLuaTidy.h"
// #include "CtrlrInlineUtilitiesGUI.h"
// #include "CtrlrLuaMethodEditor.h"

namespace luatidy{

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

} // end namespace luatidy