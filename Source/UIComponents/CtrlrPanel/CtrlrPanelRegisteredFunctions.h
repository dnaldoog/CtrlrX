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

class CtrlrPanelRegisteredFunctions : public juce::Component,
									  public juce::TableListBoxModel,
									  public juce::TextEditor::Listener,
									  public juce::Button::Listener,
									  public juce::ValueTree::Listener {
	public:
		CtrlrPanelRegisteredFunctions(CtrlrPanelEditor &owner);
		~CtrlrPanelRegisteredFunctions() override;

		// Component Callbacks
		void resized() override;
		void visibilityChanged() override;

		// TableListBoxModel Callbacks
		int getNumRows() override;
		void paintRowBackground(Graphics &g, int rowNumber, int width, int height, bool rowIsSelected) override;
		void paintCell(Graphics &g, int rowNumber, int columnId, int width, int height, bool rowIsSelected) override;
		Component *refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected,
										   Component *existingComponentToUpdate) override;
		void loadRegistryFromXml();
		void updateRegistryListener(const juce::ValueTree &registry);
		void saveRegistryToXml();
		void cellClicked(int rowNumber, int columnId, const MouseEvent &event) override;
		void cellDoubleClicked(int rowNumber, int columnId, const MouseEvent &event) override;
		bool keyPressed(const KeyPress &key) override;
		void valueTreeChildAdded(juce::ValueTree &parentTree, juce::ValueTree &childWhichHasBeenAdded);
		void valueTreeChildRemoved(juce::ValueTree &parentTree, juce::ValueTree &, int);
		void valueTreePropertyChanged(juce::ValueTree &treeWhosePropertyHasChanged, const juce::Identifier &);
		// Listeners
		void textEditorTextChanged(TextEditor &textEditor) override;
		void buttonClicked(Button *button) override;

		void refresh();
		void applyFuzzyFilter();

	private:
		CtrlrPanelEditor &owner;

		TextEditor searchField;
		TextButton refreshButton{"Refresh"};
		juce::TextButton saveButton{"Save"};
		juce::TextButton loadButton{"Load"};
		juce::TextButton clearButton{"Clear"};
		TableListBox table;
		juce::ValueTree listenedRegistry;
		void jumpToEntry(const RegisteredFunctionEntry &entry);
		void removeEntryAtRow(int rowNumber);
		void clearAllEntries();

		Array<RegisteredFunctionEntry> masterFunctionList;
		Array<RegisteredFunctionEntry> filteredFunctionList;

		enum ColumnIds { ColName = 1, ColMethod, ColLine, ColSnippet };

		JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CtrlrPanelRegisteredFunctions)
};