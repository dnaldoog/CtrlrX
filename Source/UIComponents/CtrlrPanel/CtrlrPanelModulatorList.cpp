#include "stdafx.h"
#include "CtrlrPanelModulatorList.h"
#include "../../Core/CtrlrPanel/CtrlrPanel.h" // Fixed path to point to Core!
#include "CtrlrComponents/CtrlrComponent.h"
#include "CtrlrInlineUtilitiesGUI.h"
#include "CtrlrManager/CtrlrManager.h"
#include "CtrlrPanel/CtrlrPanelCanvas.h"
#include "CtrlrPanel/CtrlrPanelEditor.h"
#include "CtrlrFuzzyMatch.h"


/* ********************************************************************************** */

namespace {
class ColumnPickerComponent : public juce::Component,
							  private juce::TextEditor::Listener,
							  private juce::ListBoxModel {
  public:
	ColumnPickerComponent(juce::StringArray columnNames, std::function<bool(int)> isVisibleFn,
						  std::function<void(int)> toggleFn)
		: names(std::move(columnNames)), isColumnVisible(std::move(isVisibleFn)), toggleColumn(std::move(toggleFn)) {
		addAndMakeVisible(searchBox);
		searchBox.setTextToShowWhenEmpty("Search columns...", juce::Colours::grey);
		searchBox.addListener(this);
		searchBox.setEscapeAndReturnKeysConsumed(true);

		addAndMakeVisible(listBox);
		listBox.setModel(this);
		listBox.setRowHeight(22);

		addAndMakeVisible(checkedFirstButton);
		checkedFirstButton.setClickingTogglesState(true);
		checkedFirstButton.setWantsKeyboardFocus(false);
		checkedFirstButton.onClick = [this] {
			rebuildFilter();
			searchBox.grabKeyboardFocus();
		};
		rebuildFilter();
		setSize(320, 360);
	}

	void resized() override {
		auto r = getLocalBounds().reduced(6);
		auto top = r.removeFromTop(26);
		checkedFirstButton.setBounds(top.removeFromRight(96));
		top.removeFromRight(4);
		searchBox.setBounds(top);
		r.removeFromTop(4);
		listBox.setBounds(r);
	}

	void parentHierarchyChanged() override {
		juce::Component::SafePointer<ColumnPickerComponent> safe(this);
		juce::MessageManager::callAsync([safe] {
			if (safe != nullptr && safe->isShowing())
				safe->searchBox.grabKeyboardFocus();
		});
	}

  private:
	// --- TextEditor::Listener ---
	void textEditorTextChanged(juce::TextEditor &) override {
		rebuildFilter();
	}
	void textEditorReturnKeyPressed(juce::TextEditor &) override {
		// Enter toggles the top match, so "type, Enter" works without the mouse
		if (filtered.size() > 0)
			toggleRow(0);
	}
	void textEditorEscapeKeyPressed(juce::TextEditor &) override {
		if (auto *box = findParentComponentOfClass<juce::CallOutBox>())
			box->dismiss();
		else if (auto *w = findParentComponentOfClass<juce::DocumentWindow>())
			w->closeButtonPressed();
	}

	// --- ListBoxModel ---
	int getNumRows() override {
		return filtered.size();
	}
	void paintListBoxItem(int row, juce::Graphics &g, int w, int h, bool selected) override {
		if (!juce::isPositiveAndBelow(row, filtered.size()))
			return;
		const int idx = filtered[row];

		if (isDefaultColumn(names[idx]))
			g.fillAll(juce::Colours::steelblue.withAlpha(0.25f));

		if (selected)
			g.fillAll(findColour(juce::TextEditor::highlightColourId).withAlpha(0.4f));

		getLookAndFeel().drawTickBox(g, *this, 4.0f, (h - 14) * 0.5f, 14.0f, 14.0f, isColumnVisible(idx), true, false,
									 false);

		g.setColour(findColour(juce::TextEditor::textColourId));
		g.setFont(juce::FontOptions(13.0f));
		g.drawText(names[idx], 26, 0, w - 30, h, juce::Justification::centredLeft, true);
	}
	void listBoxItemClicked(int row, const juce::MouseEvent &) override {
		toggleRow(row);
	}

	// --- helpers ---
	void toggleRow(int row) {
		if (!juce::isPositiveAndBelow(row, filtered.size()))
			return;
		toggleColumn(filtered[row]);
		listBox.repaint();
	}

	void rebuildFilter() {
		filtered.clear();
		const juce::String query = searchBox.getText().trim();

		if (query.isEmpty()) {
			for (int i = 0; i < names.size(); ++i)
				filtered.add(i);
		} else {
			std::vector<std::pair<double, int>> scored;

			for (int i = 0; i < names.size(); ++i) {
				const double score = CtrlrFuzz::scoreMatch(query, names[i]);
				if (score > 0.0)
					scored.push_back({score, i});
			}
			std::stable_sort(scored.begin(), scored.end(), [](auto &a, auto &b) { return a.first > b.first; });
			for (auto &s : scored)
				filtered.add(s.second);
		}

		if (checkedFirstButton.getToggleState())
			std::stable_partition(filtered.begin(), filtered.end(), [this](int idx) { return isColumnVisible(idx); });
		listBox.updateContent();
		listBox.repaint();
	}

	juce::StringArray names;
	juce::Array<int> filtered; // indices into `names` (== column index, columnId = index + 1)
	std::function<bool(int)> isColumnVisible;
	std::function<void(int)> toggleColumn;
	juce::TextButton checkedFirstButton{"Sort visible"};
	juce::TextEditor searchBox;
	juce::ListBox listBox;
};
} // namespace
class ColumnPickerWindow : public juce::DocumentWindow {
	public:
		ColumnPickerWindow(juce::Component *contentToOwn, std::function<void()> onCloseFn)
			: juce::DocumentWindow("Visible columns", juce::Colours::darkgrey, juce::DocumentWindow::closeButton),
			  onClose(std::move(onCloseFn)) {
			setUsingNativeTitleBar(true);
			setContentOwned(contentToOwn, true);
			setResizable(true, false);
			setAlwaysOnTop(true);
		}
		void closeButtonPressed() override {
			if (onClose)
				onClose();
		}

	private:
		std::function<void()> onClose;
};

CtrlrPanelModulatorList::CtrlrPanelModulatorList(CtrlrPanel &_owner)
	: owner(_owner),
	  modulatorListTree(owner) // Note: Removed modulatorList(nullptr) from initializer list since unique_ptr
							   // initializes to nullptr automatically
{
	// 0. Setup Search Controls
	addAndMakeVisible(searchLabel);
	searchLabel.setFont(juce::FontOptions(12.0f));

	addAndMakeVisible(searchField);
	searchField.addListener(this);
	searchField.setTextToShowWhenEmpty("Type to search...", juce::Colours::grey);
	searchField.setPopupMenuEnabled(false);
	searchField.addMouseListener(this, false);

	addAndMakeVisible(clearSearchButton);
	clearSearchButton.onClick = [this]() {
		searchField.clear(); // Clears text and triggers textEditorTextChanged -> applyFuzzyFilter
		applyFuzzyFilter();	 // this will reset the modulator list to show all again!
	};

	// Allocate Table
	modulatorList = std::make_unique<TableListBox>("Modulator List", this);
	addAndMakeVisible(modulatorList.get());

	// 2. Configure the table setup
	modulatorList->setName("modulatorList");
	modulatorList->getHeader().addListener(this);
	modulatorList->getHeader().setStretchToFitActive(true);
	modulatorList->setMultipleSelectionEnabled(true);
	modulatorList->setHeaderHeight(20);

	// 3. Setup the TreeView alternative layout
	addAndMakeVisible(&modulatorListTree);
	modulatorListTree.setVisible(false);

	owner.setProperty(Ids::uiPanelModulatorListViewTree, false);
	owner.setProperty(Ids::panelModulatorListAddMode, true); // Default to "Add Columns Mode" (true) on first load

	// 4. Restore settings and register listeners
	if (owner.getProperty(Ids::panelModulatorListColumns).toString() != COMBO_ITEM_NONE) {
		restoreColumns(owner.getProperty(Ids::panelModulatorListColumns));
	} else {
		resetToDefaults();
	}

	owner.addPanelListener(this);

	// Start the timer to poll for selection changes every 200ms
	startTimer(200);

	setSize(600, 400);
	refresh();
}

CtrlrPanelModulatorList::~CtrlrPanelModulatorList() {
	saveColumnState();

	owner.removePanelListener(this);
	searchField.removeMouseListener(this);

	// Keep this! We must unregister the listener before the object dies.
	if (modulatorList != nullptr)
		modulatorList->getHeader().removeListener(this);

	// deleteAndZero(modulatorList); // REMOVED! std::unique_ptr handles this automatically now.
}

void CtrlrPanelModulatorList::paint(Graphics &g) {}

void CtrlrPanelModulatorList::resized() {
	auto area = getLocalBounds().reduced(4);

	// Top Bar Layout: Label -> 200px Input Field -> 60px Clear Button
	auto searchRow = area.removeFromTop(24);
	searchLabel.setBounds(searchRow.removeFromLeft(110));
	searchRow.removeFromLeft(4);

	searchField.setBounds(searchRow.removeFromLeft(200)); // Fixed 200px width
	searchRow.removeFromLeft(4);

	clearSearchButton.setBounds(searchRow.removeFromLeft(60)); // Fixed 60px Clear button

	area.removeFromTop(6); // Vertical gap before table

	// Table and Tree fill the remaining space
	modulatorList->setBounds(area);
	modulatorListTree.setBounds(area);
}

void CtrlrPanelModulatorList::resetToDefaults() {
	auto &header = modulatorList->getHeader();
	header.removeAllColumns();

	for (const auto &c : kDefaultColumns) {
		const int index = getColumnIdForIdentifier(c.identifier);
		if (index < 0)
			continue; // identifier not in the ID tree: skip rather than add an invalid column id
		header.addColumn(c.identifier, index + 1, c.width);
	}
	saveColumnState();
}

void CtrlrPanelModulatorList::visibilityChanged() {}

void CtrlrPanelModulatorList::mouseDown(const MouseEvent &e) {
	if (e.mods.isPopupMenu()) {
		int rowNumber = -1;
		if (auto *label = dynamic_cast<Label *>(e.eventComponent)) {
			rowNumber = label->getProperties().getWithDefault("rowNumber", -1);
		} else if (e.eventComponent == &searchField) {
			rowNumber = -1;
		} else if (modulatorList != nullptr) {
			const auto pos = e.getEventRelativeTo(modulatorList.get()).getPosition();
			rowNumber = modulatorList->getRowContainingPosition(pos.x, pos.y);
		}

		showSendToLayerMenu(e, rowNumber);
		return;
	}

    if (modulatorList == nullptr)
        return;

    int rowNumber = -1;
    if (auto *label = dynamic_cast<Label *>(e.eventComponent)) {
        rowNumber = label->getProperties().getWithDefault("rowNumber", -1);
    } else {
        const auto pos = e.getEventRelativeTo(modulatorList.get()).getPosition();
        rowNumber = modulatorList->getRowContainingPosition(pos.x, pos.y);
    }

    if (rowNumber >= 0) {
        modulatorList->grabKeyboardFocus();
        modulatorList->selectRowsBasedOnModifierKeys(rowNumber, e.mods, false);
    }
}

void CtrlrPanelModulatorList::mouseUp(const MouseEvent &e) {}

void CtrlrPanelModulatorList::showSendToLayerMenu(const MouseEvent &e, int rightClickRow) {
	if (modulatorList == nullptr)
		return;

	SparseSet<int> selected = modulatorList->getSelectedRows();
	Array<int> targetRows;

	if (rightClickRow >= 0) {
		if (!selected.contains(rightClickRow)) {
			selected.clear();
			selected.addRange(Range<int>(rightClickRow, rightClickRow + 1));
			modulatorList->setSelectedRows(selected, juce::dontSendNotification);
		}
	}

	for (int i = 0; i < selected.size(); ++i)
		targetRows.add(selected[i]);

	if (targetRows.isEmpty())
		return;

	auto *canvas = owner.getEditor() != nullptr ? owner.getEditor()->getCanvas() : nullptr;
	if (canvas == nullptr)
		return;

	PopupMenu menu;
	menu.addSubMenu("Send to layer", canvas->getLayerMenu());
	juce::Rectangle<int> clickArea(e.getScreenX(), e.getScreenY(), 1, 1);
	juce::Component::SafePointer<CtrlrPanelModulatorList> safeThis(this);
	juce::Component::SafePointer<CtrlrPanelCanvas> safeCanvas(canvas);

	PU::showMenuAsyncAtArea(menu, clickArea, [safeThis, safeCanvas, targetRows](int ret) {
		if (safeThis == nullptr || safeCanvas == nullptr)
			return;

		if (ret < 4096)
			return;

		CtrlrPanelCanvasLayer *layer = safeCanvas->getLayerFromArray(ret - 4096);
		if (layer == nullptr)
			return;

		CtrlrPanelModulatorList *list = safeThis.getComponent();
		for (const int row : targetRows) {
			if (!juce::isPositiveAndBelow(row, list->copyOfModulatorList.size()))
				continue;

			CtrlrModulator *modulator = list->copyOfModulatorList[row];
			if (modulator != nullptr && modulator->getComponent() != nullptr)
				safeCanvas->assignToLayer(modulator->getComponent(), layer);
		}
	});
}

void CtrlrPanelModulatorList::copyModulatorList() {
	masterModulatorList.clear();

	for (int i = 0; i < owner.getNumModulators(); i++) {
		masterModulatorList.set(i, owner.getModulatorByIndex(i));
	}

	applyFuzzyFilter();
}

void CtrlrPanelModulatorList::modulatorChanged(CtrlrModulator *modulatorThatChanged) {
	_DBG("modulatorChanged fired for: " + (modulatorThatChanged ? modulatorThatChanged->getName() : "null"));
	if (owner.getEditor() && owner.getEditor()->getCanvas()) {
		// Get the current selection from the canvas
		SelectedItemSet<CtrlrComponent *> &selection = owner.getEditor()->getCanvas()->getSelection();
		SparseSet<int> rowsToSelect;

		for (int i = 0; i < copyOfModulatorList.size(); ++i) {
			if (CtrlrModulator *m = copyOfModulatorList[i]) {
				if (m->getComponent() && selection.isSelected(m->getComponent())) {
					rowsToSelect.addRange(Range<int>(i, i + 1));
				}
			}
		}

		// Set the selection without triggering a callback loop
		modulatorList->setSelectedRows(rowsToSelect, dontSendNotification);

		// Logic to scroll: TableListBox doesn't always expose scroll methods directly,
		// so we access the internal ListBox if the selection isn't empty.
		if (rowsToSelect.size() > 0) {
			int firstRow = rowsToSelect.getRange(0).getStart();

			// This is the most compatible way to force a scroll in JUCE 6 TableListBox:
			modulatorList->selectRow(firstRow, true, true);
		}
	}
}

void CtrlrPanelModulatorList::modulatorAdded(CtrlrModulator *modulatorThatWasAdded) {
	refresh();
}

void CtrlrPanelModulatorList::modulatorRemoved(CtrlrModulator *modulatorRemoved) {
	// The panel calls this BEFORE it deletes the modulator, so rebuild on the next message loop turn
	juce::Component::SafePointer<CtrlrPanelModulatorList> safeThis(this);
	juce::MessageManager::callAsync([safeThis] {
		if (safeThis != nullptr)
			safeThis->refresh();
	});
}

File CtrlrPanelModulatorList::getModListFile(const String &suffix) {
	return (File::getSpecialLocation(File::tempDirectory)
				.getChildFile(owner.getProperty(Ids::panelUID).toString() + ".modlist." + suffix));
}

const bool CtrlrPanelModulatorList::isComponentOffPanel(const int indexInModulatorCopy) {
	CtrlrModulator *m = copyOfModulatorList[indexInModulatorCopy];

	if (m) {
		CtrlrComponent *c = m->getComponent();
		CtrlrPanelEditor *ed = owner.getEditor();
		if (c && ed) {
			if (ed->getCanvas()->getBounds().contains(c->getBounds())) {
				return (false);
			}
		}
	}
	return (true);
}

void CtrlrPanelModulatorList::refresh() {
	copyModulatorList();
	modulatorList->updateContent();

	modulatorList->repaint();
}

const Identifier CtrlrPanelModulatorList::getColumnCtrlrId(const int columnId) {
	return (owner.getCtrlrManagerOwner()
				.getIDManager()
				.getObjectTree()
				.getChild(columnId)
				.getProperty(Ids::name)
				.toString());
}

const String CtrlrPanelModulatorList::getValueStringForColumn(CtrlrModulator *m, const Identifier columnName) {
	if (m == nullptr)
		return ("");

	if (m->getObjectTree().hasProperty(columnName)) {
		return (m->getObjectTree().getProperty(columnName));
	} else if (m->getComponent() && m->getComponent()->getObjectTree().hasProperty(columnName)) {
		return (m->getComponent()->getObjectTree().getProperty(columnName));
	} else if (m->getMidiMessagePtr() && m->getMidiMessage().getObjectTree().hasProperty(columnName)) {
		return (m->getMidiMessage().getObjectTree().getProperty(columnName));
	}
	return ("");
}

Value CtrlrPanelModulatorList::getValueForColumn(CtrlrModulator *m, const Identifier columnName) {
	if (m->getObjectTree().hasProperty(columnName)) {
		return (m->getObjectTree().getPropertyAsValue(columnName, 0));
	} else if (m->getComponent() && m->getComponent()->getObjectTree().hasProperty(columnName)) {
		return (m->getComponent()->getObjectTree().getPropertyAsValue(columnName, 0));
	} else if (m->getMidiMessagePtr() && m->getMidiMessage().getObjectTree().hasProperty(columnName)) {
		return (m->getMidiMessage().getObjectTree().getPropertyAsValue(columnName, 0));
	}

	return (Value());
}

const int CtrlrPanelModulatorList::getColumnIdForIdentifier(const String &columnName) {
	ValueTree id =
		owner.getCtrlrManagerOwner().getIDManager().getObjectTree().getChildWithProperty(Ids::name, columnName);
	if (id.isValid()) {
		return (owner.getCtrlrManagerOwner().getIDManager().getObjectTree().indexOf(id));
	}

	return (-1);
}

int CtrlrPanelModulatorList::getNumRows() {
	return (copyOfModulatorList.size());
}

void CtrlrPanelModulatorList::paintRowBackground(Graphics &g, int rowNumber, int width, int height,
												 bool rowIsSelected) {
	// https://github.com/damiensellier/CtrlrX/issues/295#issuecomment-4961237685
	if (rowIsSelected) // Updated v5.6.36
	{
		Colour rowBackgroundColour = findColour(TextButton::buttonOnColourId);

		// 1. Fill the background base
		g.fillAll(rowBackgroundColour);

		// 2. Override the macro by passing your dynamic color as the 3rd argument
		gui::drawSelectionRectangle(g, width, height, rowBackgroundColour, 1.0f, 1.0f, 0.0f,
									0.0f); // This will remove the stuborn blue gradient at the end of the selected row.
										   // @dobo365 will like that.
	}
}

juce::Component *CtrlrPanelModulatorList::refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected,
																  juce::Component *existingComponentToUpdate) {
	WeakReference<CtrlrModulator> m = copyOfModulatorList[rowNumber];

	if (m == nullptr) {
		// Never rebuild the table from inside its own update; just drop the cell
		delete existingComponentToUpdate;
		return nullptr;
	}

	// 1. Try to recycle the existing component passed in by JUCE
	auto *label = dynamic_cast<juce::Label *>(existingComponentToUpdate);

	// 2. If JUCE passed nullptr (or a different component type), create a new one
	if (label == nullptr) {
		label = new juce::Label(); // JUCE's TableListBox assumes ownership of this raw pointer
		label->setFont(juce::FontOptions(12.0f));
		label->setEditable(false, true, false);
		label->setJustificationType(juce::Justification::centred);
		label->addMouseListener(this, false);

		// UI Colour scheme initialization
		label->setColour(juce::TextEditor::highlightColourId, findColour(juce::TextEditor::highlightColourId));
		label->setColour(juce::TextEditor::textColourId, findColour(juce::TextEditor::textColourId));
		label->setColour(juce::TextEditor::backgroundColourId, findColour(juce::TextEditor::backgroundColourId));
		label->setColour(juce::TextEditor::highlightedTextColourId,
						 findColour(juce::TextEditor::highlightedTextColourId));
		label->setColour(juce::TextEditor::outlineColourId, findColour(juce::TextEditor::outlineColourId));
		label->setColour(juce::TextEditor::focusedOutlineColourId,
						 findColour(juce::TextEditor::focusedOutlineColourId));
		label->setColour(juce::TextEditor::shadowColourId, findColour(juce::TextEditor::shadowColourId));
	}
	if (isRowSelected)
		DBG("row " + String(rowNumber) +
			" selected, highlight=" + findColour(juce::TextButton::buttonOnColourId).toString() +
			" normal=" + findColour(juce::Label::backgroundColourId).toString());
	// Row selection highlights
	label->setColour(juce::Label::textColourId, isRowSelected ? findColour(juce::TextButton::textColourOnId)
															  : findColour(juce::Label::textColourId));
	label->setColour(juce::Label::backgroundColourId, isRowSelected ? findColour(juce::TextButton::buttonOnColourId)
																	: findColour(juce::Label::backgroundColourId));

	// 3. Update text & metadata on the cell component
	label->getTextValue().referTo(getValueForColumn(m, getColumnCtrlrId(columnId - 1)));
	label->getProperties().set("rowNumber", rowNumber);

	return label;
}

void CtrlrPanelModulatorList::sortOrderChanged(int newSortColumnId, bool isForwards) {
	sortColumnId = newSortColumnId;
	isSortedForward = isForwards;
	if (newSortColumnId != 0) {
		CtrlrModulatorListSorter sorter(owner, getColumnCtrlrId(newSortColumnId - 1), isForwards);
		copyOfModulatorList.sort(sorter);
		modulatorList->updateContent();
	}

	owner.setProperty(Ids::panelModulatorListColumns, modulatorList->getHeader().toString());
}

void CtrlrPanelModulatorList::selectedRowsChanged(int lastRowSelected) {
	SparseSet<int> selected = modulatorList->getSelectedRows();

	if (selected.size() <= 0)
		return;

	owner.getEditor()->getCanvas()->getSelection().deselectAll();

	for (int i = 0; i < selected.size(); i++) {
		if (CtrlrModulator *m = copyOfModulatorList[selected[i]].get()) {
			if (CtrlrComponent *c = m->getComponent())
				owner.getEditor()->getCanvas()->getSelection().addToSelection(c);
		}
	}
}

/** Sorter */
CtrlrModulatorListSorter::CtrlrModulatorListSorter(CtrlrPanel &_owner, const Identifier &attributeToSort_,
												   bool forwards)
	: attributeToSort(attributeToSort_), direction(forwards ? 1 : -1), owner(_owner) {}

int CtrlrModulatorListSorter::compareElements(CtrlrModulator *first, CtrlrModulator *second) const {
	int result = 0;

	if ((bool)owner.getProperty(Ids::panelModulatorListSortOption)) {
		result =
			CtrlrPanelModulatorList::getValueStringForColumn(first, attributeToSort.toString())
				.compareNatural(CtrlrPanelModulatorList::getValueStringForColumn(second, attributeToSort.toString()));
	} else {

		const int f = CtrlrPanelModulatorList::getValueStringForColumn(first, attributeToSort.toString()).getIntValue();
		const int s =
			CtrlrPanelModulatorList::getValueStringForColumn(second, attributeToSort.toString()).getIntValue();

		if (f > s)
			result = 1;
		if (f < s)
			result = -1;
		if (f == s)
			result = 0;
	}

	return direction * result;
}

void CtrlrPanelModulatorList::makeVisibleItem() {
	SparseSet<int> rows = modulatorList->getSelectedRows();

	for (int i = 0; i < rows.size(); i++) {
		CtrlrModulator *m = copyOfModulatorList[rows[i]];

		if (m) {
			CtrlrComponent *c = m->getComponent();
			if (c) {
				c->setTopLeftPosition(0, 0);

				if (c->getWidth() == 0)
					c->setSize(32, c->getHeight());

				if (c->getHeight() == 0)
					c->setSize(c->getWidth(), 32);
			}
		}
	}
}

ValueTree &CtrlrPanelModulatorList::getIdTree() {
	return (owner.getCtrlrManagerOwner().getIDManager().getObjectTree());
}

/** Exporters */
void CtrlrPanelModulatorList::exportListItem(const int format) {
	String result, head, body, foot;

	TableHeaderComponent &header = modulatorList->getHeader();
	if (format == 10) {
		head << "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\">";
		head << "\n<HTML>\n\t<HEAD>\n\t\t<TITLE>\n\t\t\tModulator list for " + owner.getProperty(Ids::name).toString();
		head << "\n\t\t</TITLE>\n\t</HEAD>\n\n<BODY>\n";

		head << "<table>\n\t<tr>";

		for (int modulator = 0; modulator < copyOfModulatorList.size(); modulator++) {
			body << "\n\t<tr>";

			for (int index = 0; index < header.getNumColumns(true); index++) {
				const int columnId = header.getColumnIdOfIndex(index, false);

				if (modulator == 0) {
					head << "\n\t\t<th>" << header.getColumnName(columnId) << "</th>";
				}

				body << "\n\t\t<td>"
					 << getValueStringForColumn(copyOfModulatorList[modulator], header.getColumnName(columnId))
					 << "</td>";
			}

			body << "\n\t</tr>";
		}

		head << "\n\t</tr>";
		foot << "\n</table>\n\n</BODY>";

		result = head + body + foot;

		File f = getModListFile("html");
		f.replaceWithText(result);
		URL u("file://" + f.getFullPathName());
		u.launchInDefaultBrowser();
	}

	if (format == 11) {
		for (int modulator = 0; modulator < copyOfModulatorList.size(); modulator++) {
			for (int index = 0; index < header.getNumColumns(false); index++) {
				const int columnId = header.getColumnIdOfIndex(index, false);

				if (modulator == 0) {
					head << header.getColumnName(columnId).quoted() +
								owner.getProperty(Ids::panelModulatorListCsvDelimiter).toString();
				}

				if (modulator == 1)
					head = head.substring(0, head.length() - 1);

				result
					<< getValueStringForColumn(copyOfModulatorList[modulator], header.getColumnName(columnId)).quoted();
				result << owner.getProperty(Ids::panelModulatorListCsvDelimiter).toString();
			}
			result << "\n";
		}

		File f = getModListFile("txt");
		f.replaceWithText(head + "\n" + result);
		f.startAsProcess();
	}

	if (format == 12) {
		XmlElement xml(owner.getProperty(Ids::panelModulatorListXmlRoot).toString());

		for (int modulator = 0; modulator < copyOfModulatorList.size(); modulator++) {
			XmlElement *currentMod = new XmlElement(owner.getProperty(Ids::panelModulatorListXmlModulator).toString());

			for (int index = 0; index < header.getNumColumns(false); index++) {
				const int columnId = header.getColumnIdOfIndex(index, false);
				currentMod->setAttribute(
					header.getColumnName(columnId),
					getValueStringForColumn(copyOfModulatorList[modulator], header.getColumnName(columnId)));
			}

			xml.addChildElement(currentMod);
		}

		File f = getModListFile("xml");
		f.replaceWithText(xml.createDocument(""));
		f.startAsProcess();
	}
}

void CtrlrPanelModulatorList::deleteSelected() {
	if (!owner.getEditor())
		return;
	if (!owner.getEditor()->getCanvas() || !owner.getEditor()->getSelection())
		return;

	SparseSet<int> selected = modulatorList->getSelectedRows();
	if (selected.size() <= 0)
		return;

	// Stop the timer during deletion to prevent race conditions
	stopTimer();

	owner.getEditor()->getSelection()->deselectAll();

	// Take a snapshot first: removing a modulator can change the list and its row numbers
	Array<WeakReference<CtrlrModulator>> targets;
	for (int i = 0; i < selected.size(); ++i)
		targets.add(copyOfModulatorList[selected[i]]);

	modulatorList->deselectAllRows();

	for (auto &target : targets) {
		if (CtrlrModulator *m = target.get()) {
			if (m->getComponent())
				owner.getEditor()->getCanvas()->removeComponent(m->getComponent(), false);
		}
	}

	refresh(); // copyModulatorList + updateContent + repaint

	// Restart the timer after everything has settled
	startTimer(200);
}
void CtrlrPanelModulatorList::restoreColumns(const String &columnState) {

	_DBG("Restoring column state:");
	_DBG(columnState);

	modulatorList->getHeader().removeAllColumns();

	XmlDocument doc(columnState);
	std::unique_ptr<XmlElement> xml(doc.getDocumentElement().release());

	if (xml == nullptr) {
		resetToDefaults();
		return;
	}

	if (!xml->hasTagName("TABLELAYOUT")) {
		resetToDefaults();
		return;
	}

	const int sortedColumn = xml->getIntAttribute("sortedCol");
	const bool isForwards = xml->getBoolAttribute("sortForwards");

	forEachXmlChildElement(*xml, child) {
		if (child->hasTagName("COLUMN")) {
			const int columnId = child->getIntAttribute("id");
			const int width = child->getIntAttribute("width");

			modulatorList->getHeader().addColumn(getColumnCtrlrId(columnId - 1).toString(), columnId, width);
		}
	}

	modulatorList->getHeader().setSortColumnId(sortedColumn, isForwards);
}

void CtrlrPanelModulatorList::switchView() {
	if ((bool)owner.getProperty(Ids::uiPanelModulatorListViewTree) == false) {
		/* set to tree view */
		owner.setProperty(Ids::uiPanelModulatorListViewTree, true);
		modulatorList->setVisible(false);
		modulatorListTree.setVisible(true);
	} else {
		/* set to list view */
		owner.setProperty(Ids::uiPanelModulatorListViewTree, false);
		modulatorList->setVisible(true);
		modulatorListTree.setVisible(false);
	}
}

StringArray CtrlrPanelModulatorList::getMenuBarNames() {
	const char *const names[] = {"File", "Edit", "View", nullptr};
	return StringArray(names);
}

PopupMenu CtrlrPanelModulatorList::getMenuForIndex(int topLevelMenuIndex, const String &menuName) {
	PopupMenu menu;
	if (topLevelMenuIndex == 0) {
		menu.addItem(1, "Close");
		menu.addSectionHeader("Export list");
		menu.addItem(10, "Export as HTML");
		menu.addItem(11, "Export as CSV");
		menu.addItem(12, "Export as XML");
	} else if (topLevelMenuIndex == 1) /* Edit */
	{
		menu.addItem(2, "Delete selected");
		menu.addItem(7, "Make selected visible on canvas");
	} else if (topLevelMenuIndex == 2) /* View */
	{
		menu.addItem(4, "Refresh view");
		menu.addItem(5, "Sort using lexicographical algorithm", true,
					 (bool)owner.getProperty(Ids::panelModulatorListSortOption));
		menu.addItem(6, "Sort using simple numeric comparison", true,
					 !(bool)owner.getProperty(Ids::panelModulatorListSortOption));
		menu.addSeparator();
		menu.addItem(
			3, (bool)owner.getProperty(Ids::uiPanelModulatorListViewTree) ? "Switch to List" : "Switch to Tree", true);
		PopupMenu m;
		for (int i = 0; i < getIdTree().getNumChildren(); i++) {
			m.addItem(8192 + i, getIdTree().getChild(i).getProperty(Ids::name), true,
					  modulatorList->getHeader().isColumnVisible(i + 1));
		}

const bool searchMode = (bool)owner.getProperty(Ids::panelModulatorListAddMode);

menu.addItem(15, "Searchable column picker", true, searchMode);

if (searchMode)
	menu.addItem(14, "Visible columns...");
else
	menu.addSubMenu("Visible columns", m);

menu.addItem(13, "Reset columns to default");

	}
	return (menu);
}

void CtrlrPanelModulatorList::menuItemSelected(int menuItemID, int topLevelMenuIndex) {
	if (menuItemID == 1) {
		// close handle
		owner.getWindowManager().toggle(CtrlrPanelWindowManager::ModulatorList, false);
	}
	if (menuItemID == 2) {
		deleteSelected();
	} else if (menuItemID == 3) {
		switchView();
	} else if (menuItemID == 14) {
		showColumnPicker();
	} else if (menuItemID >= 8192) {
		handleColumnSelection(menuItemID);
	} else if (menuItemID == 4) {
		refresh();
	} else if (menuItemID == 5 || menuItemID == 6 || menuItemID == 15) {
		handleSortSelection(menuItemID);
	} else if (menuItemID == 7) {
		makeVisibleItem();
	} else if (menuItemID == 10 || menuItemID == 11 || menuItemID == 12) {
		exportListItem(menuItemID);
	} else if (menuItemID == 13) {
		resetToDefaults();
	}
}

void CtrlrPanelModulatorList::handleColumnSelection(const int itemId) {
	if (modulatorList->getHeader().isColumnVisible((itemId - 8192) + 1)) {
		modulatorList->getHeader().removeColumn((itemId - 8192) + 1);
	} else {
		modulatorList->getHeader().addColumn(getColumnCtrlrId(itemId - 8192).toString(), (itemId - 8192) + 1, 60);
	}

	// owner.setProperty (Ids::panelModulatorListColumns, modulatorList->getHeader().toString());
	saveColumnState();
}

void CtrlrPanelModulatorList::handleSortSelection(const int itemId) {
	if (itemId == 5)
		owner.setProperty(Ids::panelModulatorListSortOption, true);
	if (itemId == 6)
		owner.setProperty(Ids::panelModulatorListSortOption, false);
	if (itemId == 15) {
		const bool togglingAddMode = !owner.getProperty(Ids::panelModulatorListAddMode);
		DBG("Toggling Add Mode: " + String(togglingAddMode ? "true" : "false"));
		owner.setProperty(Ids::panelModulatorListAddMode, togglingAddMode);
	}

	modulatorList->updateContent();
}

void CtrlrPanelModulatorList::timerCallback() {
	if (owner.getEditor() == nullptr)
		return;

	CtrlrPanelCanvas *canvas = owner.getEditor()->getCanvas();
	if (canvas == nullptr)
		return;

	SelectedItemSet<CtrlrComponent *> &selection = canvas->getSelection();
	juce::SparseSet<int> newSelection;

	for (int i = 0; i < copyOfModulatorList.size(); ++i) {
		CtrlrModulator *m = copyOfModulatorList[i].get();
		if (m == nullptr)
			continue; // Skip deleted/stale entries safely

		if (m->getComponent() != nullptr && selection.isSelected(m->getComponent())) {
			newSelection.addRange(juce::Range<int>(i, i + 1));
		}
	}

	if (newSelection != modulatorList->getSelectedRows()) {
		modulatorList->setSelectedRows(newSelection, juce::dontSendNotification);

		if (newSelection.size() > 0) {
			modulatorList->selectRow(newSelection.getRange(0).getStart(), true, true);
		}

		modulatorList->repaint();
	}
}

void CtrlrPanelModulatorList::tableColumnsChanged(TableHeaderComponent *) {
	saveColumnState();
}

void CtrlrPanelModulatorList::tableColumnsResized(TableHeaderComponent *t) {
	saveColumnState();
}

void CtrlrPanelModulatorList::tableSortOrderChanged(TableHeaderComponent *) {
	saveColumnState();
}

void CtrlrPanelModulatorList::tableColumnDraggingChanged(TableHeaderComponent *, int) {
	saveColumnState();
}

void CtrlrPanelModulatorList::saveColumnState() {
	const String state = modulatorList->getHeader().toString();

	_DBG("Saving column state:");
	_DBG(state);

	owner.setProperty(Ids::panelModulatorListColumns, state);
}
void CtrlrPanelModulatorList::textEditorTextChanged(juce::TextEditor &editor) {
	if (&editor == &searchField) {
		applyFuzzyFilter();
	}
}

void CtrlrPanelModulatorList::applyFuzzyFilter() {
	const juce::String query = searchField.getText().trim();
	copyOfModulatorList.clear();

	if (query.isEmpty()) {
		for (int i = 0; i < masterModulatorList.size(); ++i)
			copyOfModulatorList.add(masterModulatorList[i]);
	} else {
		struct ScoredModulator {
				WeakReference<CtrlrModulator> mod;
				double score;
		};

		std::vector<ScoredModulator> scoredList;

		for (int i = 0; i < masterModulatorList.size(); ++i) {
			CtrlrModulator *m = masterModulatorList[i].get();
			if (!m)
				continue;

			const double score = CtrlrFuzz::scoreMatch(query, m->getName());
			if (score > 0.0)
				scoredList.push_back({masterModulatorList[i], score});
		}

		std::stable_sort(scoredList.begin(), scoredList.end(),
						 [](const ScoredModulator &a, const ScoredModulator &b) { return a.score > b.score; });

		for (const auto &item : scoredList)
			copyOfModulatorList.add(item.mod);
	}

	if (modulatorList != nullptr) {
		modulatorList->updateContent();
		modulatorList->repaint();
	}

	modulatorListTree.setSearchFilter(query);
}

void CtrlrPanelModulatorList::showColumnPicker() {
#if JUCE_LINUX
	const bool useFloatingWindow = true;
#else
	const bool useFloatingWindow = false;
#endif

	// Already open as a floating window: just bring it forward
	if (columnPickerWindow != nullptr) {
		columnPickerWindow->toFront(true);
		return;
	}

	juce::StringArray names;
	for (int i = 0; i < getIdTree().getNumChildren(); ++i)
		names.add(getIdTree().getChild(i).getProperty(Ids::name).toString());

	juce::Component::SafePointer<CtrlrPanelModulatorList> safe(this);

	auto *picker = new ColumnPickerComponent(
		names,
		[safe](int i) { return safe != nullptr && safe->modulatorList->getHeader().isColumnVisible(i + 1); },
		[safe](int i) {
			if (safe != nullptr)
				safe->handleColumnSelection(8192 + i);
		});

	if (useFloatingWindow) {
		columnPickerWindow = std::make_unique<ColumnPickerWindow>(picker, [safe] {
			// delete asynchronously, never from inside the window's own close handler
			juce::MessageManager::callAsync([safe] {
				if (safe != nullptr)
					safe->columnPickerWindow.reset();
			});
		});
		columnPickerWindow->centreAroundComponent(this, columnPickerWindow->getWidth(),
												   columnPickerWindow->getHeight());
		columnPickerWindow->setVisible(true);
		return;
	}

	juce::CallOutBox::launchAsynchronously(std::unique_ptr<juce::Component>(picker),
										   modulatorList->getHeader().getScreenBounds(), nullptr);
}