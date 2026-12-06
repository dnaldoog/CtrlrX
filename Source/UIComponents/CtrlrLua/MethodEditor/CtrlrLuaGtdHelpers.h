/*
  ==============================================================================

    CtrlrLuaGtdHelpers.h
    Created: 6 Dec 2026 10:20:22am
    Author:  zan64

  ==============================================================================
*/

#pragma once
#include "stdafx.h"

#include "CtrlrMacros.h"
#include "Methods/CtrlrLuaMethodManager.h"
#include <JuceHeader.h>

class CtrlrLuaMethodEditor;
class CtrlrLuaMethod;

namespace gtd {
  enum FunctionPopupMenuIds {
    registerFunctionMenuId = 1001, goToDefinitionMenuId = 1002, luaTidy = 1003
  };
  struct LuaTableParts {
    juce::String prefix; // e.g. "myTable = " or "local t = "
    juce::StringArray items;
    juce::String suffix; // e.g. "" or trailing comment
    bool isTableLiteral = false;
  };

  void emitCleanLine(juce::StringArray & outLines,
    const juce::String & line,
      int & consecutiveBlankLines,
      int maxConsecutiveBlankLines = 1);

  bool isKeywordAt(const juce::String & s, int pos,const char * kw);
  int findMatchingCloseParent(const juce::String & s, int openParentIndex);
  bool splitTrailingInlineEnd(const juce::String & trimmedLine,juce::String & beforeEndOut,juce::String & endTokenOut);
  bool startsWithKeyword(const juce::String & trimmed,const juce::String & kw);
  juce::String stripLuaLineForIndentCheck(const juce::String & rawLine);
  void appendCharOutsideQuotesOrComment(const juce::String & source, juce::StringArray & collapsedLines);
  bool tryFormatTableLine(const juce::String & line,int indentLevel,const juce::String & indentUnit,juce::StringArray & outLines,int nestedMaxInlineItems = 2);
  bool startsWithKeyword(const juce::String & trimmed,const juce::String & kw);
  juce::String beautifyLuaSource(const juce::String & source,const juce::String & indentUnit = "\t");
  void jumpEditorToLine(juce::CodeEditorComponent * editor, juce::CodeDocument & doc, int oneBasedLine);
  int findDefinitionLineInText(const juce::String & codeText,const juce::String & symbol);
  int findDefinitionLineInDocument(const juce::CodeDocument & doc,const juce::String & symbol,int preferredOneBasedLine);
  juce::String matchFunctionDefinitionOnLine(const juce::String & line,const juce::String & symbol);

  bool reregisterAndJumpAcrossMethods(CtrlrLuaMethodEditor & owner,const CtrlrLuaMethod * currentMethod,juce::ValueTree entry,const juce::String & symbol, int & targetLine);
  juce::String extractIdentifierAt(const juce::String & text, int index);
  juce::ValueTree findFunctionEntry(const juce::ValueTree & registryOrParent,const juce::String & symbol);

  juce::ValueTree findOrCreateFunctionRegistry(juce::ValueTree parentTree);
  bool isIdentifierChar(juce::juce_wchar ch);
  void syncEntryLineIfFound(juce::ValueTree entry,const juce::CodeDocument & doc,const juce::String & symbol,int & lineNumber);
  juce::ValueTree findOrCreateFunctionRegistry(juce::ValueTree parentTree);

}