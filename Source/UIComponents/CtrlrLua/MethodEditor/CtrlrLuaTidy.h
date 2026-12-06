/*
  ==============================================================================

    CtrlrLuaTidy.h
    Created: 6 Dec 2026 5:04:42pm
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



namespace luatidy {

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


} // end namespace luatidy
