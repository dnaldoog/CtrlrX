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

int findDefinitionLineInText(const juce::String &codeText, const juce::String &symbol);
int findDefinitionLineInDocument(const juce::CodeDocument &doc, const juce::String &symbol, int preferredOneBasedLine);
juce::String matchFunctionDefinitionOnLine(const juce::String &line, const juce::String &symbol);

bool reregisterAndJumpAcrossMethods(CtrlrLuaMethodEditor &owner, const CtrlrLuaMethod *currentMethod,
									juce::ValueTree entry, const juce::String &symbol, int &targetLine);
juce::String extractIdentifierAt(const juce::String &text, int index);
juce::ValueTree findFunctionEntry(const juce::ValueTree &registryOrParent, const juce::String &symbol);

juce::ValueTree findOrCreateFunctionRegistry(juce::ValueTree parentTree);
bool isIdentifierChar(juce::juce_wchar ch);
void syncEntryLineIfFound(juce::ValueTree entry, const juce::CodeDocument &doc, const juce::String &symbol,
						  int &lineNumber);
juce::ValueTree findOrCreateFunctionRegistry(juce::ValueTree parentTree);
void jumpEditorToLine(juce::CodeEditorComponent *editor, juce::CodeDocument &doc, int oneBasedLine);
} // namespace gtd