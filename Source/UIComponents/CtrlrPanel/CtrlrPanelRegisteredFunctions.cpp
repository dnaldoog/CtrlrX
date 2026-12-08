/*
  ==============================================================================

    CtrlrPanelRegisteredFunctions.cpp
    Created: 7 Dec 2026 1:51:40pm
    Author:  zan64

  ==============================================================================
*/

#include "CtrlrPanelRegisteredFunctions.h"
#include "CtrlrPanel/CtrlrPanelEditor.h"
#include "CtrlrPanel/CtrlrPanel.h"
#include "CtrlrFuzzyMatch.h"
#include "../CtrlrLua/MethodEditor/CtrlrLuaMethodEditor.h"
#include "../CtrlrWindowManagers/CtrlrPanelWindowManager.h"
#include "../CtrlrLua/MethodEditor/CtrlrLuaGtdHelpers.h"
#include "CtrlrInlineUtilitiesGUI.h"

CtrlrPanelRegisteredFunctions::CtrlrPanelRegisteredFunctions(CtrlrPanelEditor& _owner)
    : owner(_owner)
{
    searchField.setTextToShowWhenEmpty("Filter registered functions...", Colours::grey);
    searchField.addListener(this);
    addAndMakeVisible(searchField);

    refreshButton.addListener(this);
	addAndMakeVisible(refreshButton);
	addAndMakeVisible(saveButton);
	addAndMakeVisible(loadButton);
	addAndMakeVisible(clearButton);

	saveButton.onClick = [this] { saveRegistryToXml(); };
	loadButton.onClick = [this] { loadRegistryFromXml(); };
	clearButton.onClick = [this] { clearAllEntries(); };

	addAndMakeVisible(table);
    table.setModel(this);
    table.setOutlineThickness(1);
    table.setHeaderHeight(24);
    table.setRowHeight(22);
    table.setMultipleSelectionEnabled(false);
    table.setWantsKeyboardFocus(true);

    auto& header = table.getHeader();
    header.addColumn("Function", ColName, 180, 100, 400);
	header.addColumn("Doc", ColMethod, 150, 90, 300);
	header.addColumn("Line", ColLine, 70, 50, 100);
    header.addColumn("Snippet", ColSnippet, 320, 140, 800);

    refresh();

}

CtrlrPanelRegisteredFunctions::~CtrlrPanelRegisteredFunctions()
{
    searchField.removeListener(this);
    refreshButton.removeListener(this);

    if (listenedRegistry.isValid())
        listenedRegistry.removeListener(this);
}

void CtrlrPanelRegisteredFunctions::updateRegistryListener(const juce::ValueTree& newRegistry)
{
    if (listenedRegistry == newRegistry)
        return;

    if (listenedRegistry.isValid())
        listenedRegistry.removeListener(this);

    listenedRegistry = newRegistry;

    if (listenedRegistry.isValid())
        listenedRegistry.addListener(this);
}

void CtrlrPanelRegisteredFunctions::refresh()
{
    masterFunctionList.clear();

    juce::ValueTree registry = gtd::findOrCreateFunctionRegistry(owner.getOwner().getPanelTree());
	//   DBG("RegisteredFunctions count: " + juce::String(registry.isValid() ? registry.getNumChildren() : -1));
	//   DBG("Registry XML:\n" + (registry.isValid() ? registry.createXml()->toString() : "invalid"));
	//   if (listenedRegistry.isValid())
	//       DBG("listenedRegistry is valid");
	//   else
	//       DBG("listenedRegistry is invalid");
	if (registry.isValid()) {
		updateRegistryListener(registry);
		if (const auto xml = registry.createXml())
			//   DBG("[refresh() registry XML]\n" + xml->toString());
			//   DBG("Registry parent type: " + registry.getParent().getType().toString());

			for (int i = 0; i < registry.getNumChildren(); ++i) {
				const juce::ValueTree child = registry.getChild(i);
				if (!child.hasType("regfunc") && !child.hasType("FUNCTION"))
					continue;

				RegisteredFunctionEntry item;
				item.name = child.getProperty("name").toString();
				item.method = child.getProperty("method").toString();
				item.file = child.getProperty("file").toString();
				item.line = static_cast<int>(child.getProperty("line", 1));
				item.snippet = child.getProperty("snippet").toString().trim();

				if (item.name.isNotEmpty())
					masterFunctionList.add(item);
			}
  }

	applyFuzzyFilter();
    table.updateContent();
}

void CtrlrPanelRegisteredFunctions::applyFuzzyFilter()
{
    const juce::String query = searchField.getText().trim();
    filteredFunctionList.clear();

    if (query.isEmpty())
    {
        filteredFunctionList = masterFunctionList;
    }
    else
    {
        struct ScoredFunction
        {
            RegisteredFunctionEntry item;
            double score;
        };

        std::vector<ScoredFunction> scoredList;

        for (int i = 0; i < masterFunctionList.size(); ++i)
        {
            const auto& entry = masterFunctionList[i];
            const double nameScore   = CtrlrFuzz::scoreMatch(query, entry.name);
            const double methodScore = CtrlrFuzz::scoreMatch(query, entry.method) * 0.85;
            const double bestScore   = juce::jmax(nameScore, methodScore);

            if (bestScore > 0.0)
                scoredList.push_back({ entry, bestScore });
        }

        std::stable_sort(scoredList.begin(), scoredList.end(),
                         [](const ScoredFunction& a, const ScoredFunction& b) { return a.score > b.score; });

        for (const auto& scored : scoredList)
            filteredFunctionList.add(scored.item);
    }

    table.updateContent();
    table.repaint();
}

void CtrlrPanelRegisteredFunctions::textEditorTextChanged(TextEditor&)
{
    applyFuzzyFilter();
}

void CtrlrPanelRegisteredFunctions::buttonClicked(Button* b)
{
    if (b == &refreshButton)
        refresh();
}

int CtrlrPanelRegisteredFunctions::getNumRows()
{
    return filteredFunctionList.size();
}

void CtrlrPanelRegisteredFunctions::visibilityChanged()
{
    if (isShowing())
    {
        refresh();
        repaint();
    }
}

void CtrlrPanelRegisteredFunctions::paintRowBackground(Graphics& g, int rowNumber, int width, int height, bool rowIsSelected)
{
    if (rowIsSelected)
        g.fillAll(findColour(TextEditor::highlightColourId));
    else if (rowNumber % 2 == 1)
        g.fillAll(findColour(ListBox::backgroundColourId).darker(0.05f));
    else
        g.fillAll(findColour(ListBox::backgroundColourId));
}

void CtrlrPanelRegisteredFunctions::paintCell(Graphics& g, int rowNumber, int columnId, int width, int height, bool rowIsSelected)
{
    ignoreUnused(rowIsSelected);

    if (rowNumber < 0 || rowNumber >= filteredFunctionList.size())
        return;

    const auto& entry = filteredFunctionList[rowNumber];

    g.setColour(findColour(ListBox::textColourId));
    g.setFont(13.0f);

    juce::String text;
    juce::Justification align = juce::Justification::centredLeft;

    switch (columnId)
    {
        case ColName:    text = entry.name; break;
        case ColMethod:  text = entry.method; break;
        case ColLine:    text = juce::String(entry.line); align = juce::Justification::centredRight; break;
        case ColSnippet: text = entry.snippet; break;
        default:         return;
    }

    g.drawText(text, 6, 0, width - 12, height, align, true);
}
void CtrlrPanelRegisteredFunctions::valueTreeChildAdded(juce::ValueTree& parentTree, juce::ValueTree& childWhichHasBeenAdded)
{
    DBG("valueTreeChildAdded: parent=" + parentTree.getType().toString()
        + " child=" + childWhichHasBeenAdded.getType().toString()
        + " match=" + juce::String(parentTree == listenedRegistry ? 1 : 0));

    if (parentTree == listenedRegistry)
        refresh();
}

void CtrlrPanelRegisteredFunctions::valueTreeChildRemoved(juce::ValueTree& parentTree, juce::ValueTree&, int)
{
    if (parentTree == listenedRegistry)
        refresh();
}

void CtrlrPanelRegisteredFunctions::valueTreePropertyChanged(juce::ValueTree& treeWhosePropertyHasChanged, const juce::Identifier&)
{
    if (treeWhosePropertyHasChanged.getParent() == listenedRegistry)
        refresh();
}

Component* CtrlrPanelRegisteredFunctions::refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* existingComponentToUpdate)
{
    ignoreUnused(rowNumber, columnId, isRowSelected, existingComponentToUpdate);
    return nullptr;
}

void CtrlrPanelRegisteredFunctions::cellClicked(int rowNumber, int columnId, const MouseEvent& event)
{
    ignoreUnused(columnId);

    if (rowNumber < 0 || rowNumber >= filteredFunctionList.size())
        return;

    const auto& entry = filteredFunctionList[rowNumber];

    if (event.mods.isPopupMenu())
    {
        juce::PopupMenu menu;
        menu.addItem(1, "Go to Definition");
        menu.addSeparator();
        menu.addItem(2, "Remove Registered Function");

        menu.showMenuAsync(juce::PopupMenu::Options(), [this, rowNumber, entry](int result)
        {
            if (result == 1)
                jumpToEntry(entry);
            else if (result == 2)
                removeEntryAtRow(rowNumber);
        });
        return;
    }

    if (event.mods.isCommandDown())
    {
        removeEntryAtRow(rowNumber);
    }
}

void CtrlrPanelRegisteredFunctions::cellDoubleClicked(int rowNumber, int columnId, const MouseEvent& event)
{
    ignoreUnused(columnId, event);

    if (rowNumber < 0 || rowNumber >= filteredFunctionList.size())
        return;

    jumpToEntry(filteredFunctionList[rowNumber]);
}

bool CtrlrPanelRegisteredFunctions::keyPressed(const KeyPress& key)
{
    if (key == juce::KeyPress::deleteKey || key == juce::KeyPress::backspaceKey)
    {
        const int selectedRow = table.getSelectedRow();
        if (selectedRow >= 0 && selectedRow < filteredFunctionList.size())
        {
            removeEntryAtRow(selectedRow);
            return true;
        }
    }

    return false;
}

void CtrlrPanelRegisteredFunctions::jumpToEntry(const RegisteredFunctionEntry& entry)
{
    juce::ValueTree regEntry = gtd::findFunctionEntry(owner.getOwner().getPanelTree(), entry.name);
    int targetLine = regEntry.isValid() ? static_cast<int>(regEntry.getProperty("line", entry.line)) : entry.line;
    juce::String targetMethodName = regEntry.isValid() ? regEntry.getProperty("method").toString() : entry.method;

    if (targetMethodName.isEmpty())
    {
        AW::showMessageBox(AW::Info, "Go to Definition", "No target method recorded for \"" + entry.name + "\".");
        return;
    }
    
CtrlrLuaMethodEditor* methodEditor = nullptr;

if (CtrlrPanelWindowManager* windowManager = &owner.getOwner().getWindowManager())
{
    windowManager->show(CtrlrPanelWindowManager::LuaMethodEditor);
    methodEditor = dynamic_cast<CtrlrLuaMethodEditor*>(
        windowManager->getContent(CtrlrPanelWindowManager::LuaMethodEditor));
}

if (methodEditor == nullptr)
{
    AW::showMessageBox(AW::Info, "Go to Definition", "Lua Method Editor is not open.");
    return;
}

CtrlrLuaMethodCodeEditor* destEditor = methodEditor->openAndFocusMethodEditor(targetMethodName);
if (destEditor == nullptr)
{
    AW::showMessageBox(AW::Info, "Go to Definition", "Method \"" + targetMethodName + "\" was not found.");
    return;
}

    juce::CodeDocument& destDoc = destEditor->getCodeDocument();
    juce::CodeEditorComponent* destComponent = destEditor->getCodeComponent();
    CtrlrLuaMethod* destMethod = destEditor->getMethod();

    const int foundLine = gtd::findDefinitionLineInDocument(destDoc, entry.name, targetLine);
    if (foundLine > 0)
    {
        if (foundLine != targetLine)
        {
            targetLine = foundLine;
            if (regEntry.isValid())
            {
                regEntry.setProperty("line", targetLine, nullptr);
                regEntry.setProperty("snippet", destDoc.getLine(targetLine - 1).trim(), nullptr);
                refresh();
            }
        }

        gtd::jumpEditorToLine(destComponent, destDoc, targetLine);
        return;
    }

    if (gtd::reregisterAndJumpAcrossMethods(*methodEditor, destMethod, regEntry, entry.name, targetLine))
    {
        refresh();
        return;
    }

    AW::showMessageBox(AW::Info, "Go to Definition",
                       "Could not locate definition for \"" + entry.name + "\" in any Lua method.");
}

void CtrlrPanelRegisteredFunctions::removeEntryAtRow(int rowNumber)
{
    if (rowNumber < 0 || rowNumber >= filteredFunctionList.size())
        return;

    const auto target = filteredFunctionList[rowNumber];
    juce::ValueTree registry = gtd::findOrCreateFunctionRegistry(owner.getOwner().getPanelTree());
    if (!registry.isValid())
        return;

    for (int i = registry.getNumChildren() - 1; i >= 0; --i)
    {
        const juce::ValueTree child = registry.getChild(i);
        const bool sameName = child.getProperty("name").toString() == target.name;
        const bool sameMethod = target.method.isEmpty() || child.getProperty("method").toString() == target.method;

        if (sameName && sameMethod)
        {
            registry.removeChild(i, nullptr);
            break;
        }
    }

    refresh();
}
void CtrlrPanelRegisteredFunctions::clearAllEntries()
{
    juce::ValueTree registry = gtd::findOrCreateFunctionRegistry(owner.getOwner().getPanelTree());
    if (!registry.isValid() || registry.getNumChildren() == 0)
        return;

    const int count = registry.getNumChildren();
    const juce::String message = "Remove all " + juce::String(count)
                               + (count == 1 ? " registered function" : " registered functions")
                               + " from this panel?";

    juce::Component::SafePointer<CtrlrPanelRegisteredFunctions> safeThis(this);

    auto options = juce::MessageBoxOptions::makeOptionsOkCancel(
        juce::MessageBoxIconType::WarningIcon,
        "Clear Registered Functions",
        message,
        "Clear All",
        "Cancel",
        this);

    juce::AlertWindow::showAsync(options, [safeThis, registry](int result) mutable
    {
        if (result == 0 || safeThis == nullptr)
            return;

        if (registry.isValid())
            registry.removeAllChildren(nullptr);

        safeThis->refresh();
    });
}

void CtrlrPanelRegisteredFunctions::resized()
{
    DBG("CtrlrPanelRegisteredFunctions::resized -> bounds: " + getLocalBounds().toString());
    const int margin = 8;
    const int buttonWidth = 72;
    const int buttonHeight = 32;
    const int barTop = getHeight() - 48 + margin;

    table.setBounds(0, 0, getWidth(), getHeight() - 48);

    saveButton.setBounds(margin, barTop, buttonWidth, buttonHeight);
    loadButton.setBounds(2 * margin + buttonWidth, barTop, buttonWidth, buttonHeight);
    clearButton.setBounds(getWidth() - buttonWidth - margin, barTop, buttonWidth, buttonHeight);
}

void CtrlrPanelRegisteredFunctions::saveRegistryToXml() {
	juce::ValueTree registry = gtd::findOrCreateFunctionRegistry(owner.getOwner().getPanelTree());
	if (!registry.isValid())
		return;

	auto chooser = std::make_shared<juce::FileChooser>(
		"Save Registered Functions",
		juce::File::getSpecialLocation(juce::File::userDocumentsDirectory).getChildFile("registered_functions.xml"),
		"*.xml");

	chooser->launchAsync(juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles,
						 [registry, chooser](const juce::FileChooser &fc) {
							 const juce::File target = fc.getResult();
							 if (target == juce::File{})
								 return;

							 if (const auto xml = registry.createXml())
								 xml->writeTo(target.withFileExtension(".xml"));
						 });
}

void CtrlrPanelRegisteredFunctions::loadRegistryFromXml() {
	juce::ValueTree registry = gtd::findOrCreateFunctionRegistry(owner.getOwner().getPanelTree());
	if (!registry.isValid())
		return;

	auto chooser = std::make_shared<juce::FileChooser>(
		"Load Registered Functions", juce::File::getSpecialLocation(juce::File::userDocumentsDirectory), "*.xml");

	chooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
						 [this, registry, chooser](const juce::FileChooser &fc) mutable {
							 const juce::File source = fc.getResult();
							 if (!source.existsAsFile())
								 return;

							 const std::unique_ptr<juce::XmlElement> parsedXml = juce::XmlDocument::parse(source);
							 if (parsedXml == nullptr)
								 return;

							 const juce::ValueTree importedTree = juce::ValueTree::fromXml(*parsedXml);
							 if (!importedTree.isValid())
								 return;

							 for (int i = 0; i < importedTree.getNumChildren(); ++i) {
								 const juce::ValueTree importedChild = importedTree.getChild(i);
								 if (!importedChild.hasType("regfunc") && !importedChild.hasType("FUNCTION"))
									 continue;

								 const juce::String symbol = importedChild.getProperty("name").toString();
								 if (symbol.isEmpty())
									 continue;

								 juce::ValueTree entry = gtd::findFunctionEntry(registry, symbol);
								 if (!entry.isValid()) {
									 entry = juce::ValueTree("regfunc");
									 registry.appendChild(entry, nullptr);
								 }

								 entry.setProperty("name", symbol, nullptr);
								 entry.setProperty("method", importedChild.getProperty("method"), nullptr);
								 entry.setProperty("file", importedChild.getProperty("file"), nullptr);
								 entry.setProperty("line", importedChild.getProperty("line", 1), nullptr);
								 entry.setProperty("snippet", importedChild.getProperty("snippet"), nullptr);
							 }

							 refresh();
						 });
}
