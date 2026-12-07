/*
  ==============================================================================

    CtrlrPanelRegisteredFunctions.h
    Created: 7 Dec 2026 1:51:40pm
    Author:  zan64

  ==============================================================================
*/

#pragma once

#include "CtrlrMacros.h"
#include "../CtrlrLua/MethodEditor/CtrlrLuaMethodCodeEditor.h"
#include <rapidfuzz/fuzz.hpp>

class CtrlrPanelEditor;

struct RegisteredFunctionEntry
{
    String name;
    String method;
    String file;
    int line = 1;
    String snippet;
};

class CtrlrPanelRegisteredFunctions : public Component,
                                      public TableListBoxModel,
                                      public TextEditor::Listener,
                                      public Button::Listener
{
public:
    CtrlrPanelRegisteredFunctions(CtrlrPanelEditor& owner);
    ~CtrlrPanelRegisteredFunctions() override = default;

    // Component Callbacks
    void resized() override;
    void visibilityChanged() override;

    // TableListBoxModel Callbacks
    int getNumRows() override;
    void paintRowBackground(Graphics& g, int rowNumber, int width, int height, bool rowIsSelected) override;
    void paintCell(Graphics& g, int rowNumber, int columnId, int width, int height, bool rowIsSelected) override;
    Component* refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* existingComponentToUpdate) override;
void cellClicked(int rowNumber, int columnId, const MouseEvent& event) override;
void cellDoubleClicked(int rowNumber, int columnId, const MouseEvent& event) override;
bool keyPressed(const KeyPress& key) override;

    // Listeners
    void textEditorTextChanged(TextEditor& textEditor) override;
    void buttonClicked(Button* button) override;

    void refresh();
    void applyFuzzyFilter();

private:
    CtrlrPanelEditor& owner;

    TextEditor searchField;
    TextButton refreshButton { "Refresh" };
    TextButton clearAllButton { "Clear All" };
    TableListBox table;
void jumpToEntry(const RegisteredFunctionEntry& entry);
void removeEntryAtRow(int rowNumber);
void clearAllEntries();
    Array<RegisteredFunctionEntry> masterFunctionList;
    Array<RegisteredFunctionEntry> filteredFunctionList;

    enum ColumnIds
    {
        ColName = 1,
        ColMethod,
        ColLine,
        ColSnippet
    };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CtrlrPanelRegisteredFunctions)
};