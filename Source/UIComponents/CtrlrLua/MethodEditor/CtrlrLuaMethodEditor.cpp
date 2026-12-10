#include "CtrlrLuaMethodEditor.h"
#include "CtrlrInlineUtilitiesGUI.h"
#include "CtrlrLog.h"
#include "CtrlrLua/MethodEditor/CtrlrLuaMethodEditorCommandIDs.h" // Added v5.6.34.
#include "CtrlrLuaManager.h"
#include "CtrlrLuaMethodCodeEditor.h"
#include "CtrlrLuaMethodCodeEditorSettings.h"
#include "CtrlrLuaMethodEditorTabs.h"
#include "CtrlrLuaMethodFind.h"
#include "CtrlrManager/CtrlrManager.h"
#include "CtrlrPanel/CtrlrPanel.h"
#include "CtrlrPropertyEditors/CtrlrPropertyComponent.h"
#include "CtrlrWindowManagers/CtrlrDialogWindow.h"
#include "CtrlrWindowManagers/CtrlrManagerWindowManager.h"
#include "stdafx.h"
#include <memory>

String sanitizeClassName(String name) {
	name = name.trim();
	if (name.isNotEmpty()) {
		// Capitalize the first letter for standard class convention
		name = name.substring(0, 1).toUpperCase() + name.substring(1);
	}
	DBG("Sanitized " << name);
	return name;
}

CtrlrLuaMethodEditor::CtrlrLuaMethodEditor(CtrlrPanel &_owner)
	: owner(_owner),
	  methodEditArea(nullptr),
	  methodTree(nullptr),
	  resizer(nullptr),
	  caseCansitive(true),
	  lookInString("Current"),
	  searchInString("Editor"),
	  findDialogActive(false),
	  currentSearchString("") {
	addAndMakeVisible(resizer = new StretchableLayoutResizerBar(&layoutManager, 1, true));
	addAndMakeVisible(methodTree = new CtrlrValueTreeEditorTree("LUA METHOD TREE", owner));
	addAndMakeVisible(methodEditArea = new CtrlrLuaMethodEditArea(*this));

	methodTree->setRootItem(
		new CtrlrValueTreeEditorItem(*this, getMethodManager().getManagerTree(), Ids::luaMethodName));
	methodTree->setMultiSelectEnabled(true);
	methodTree->TreeView::setColour(TreeView::dragAndDropIndicatorColourId, Colours::lime);

	getMethodManager().setMethodEditor(this);

	layoutManager.setItemLayout(0, -0.001, -1.0, -0.29);
	layoutManager.setItemLayout(1, 8, 8, 8);
	layoutManager.setItemLayout(2, -0.001, -1.0, -0.69);

	addKeyListener(this);
	componentTree.addListener(this);
	CtrlrLuaMethodCodeEditorSettings::loadSharedSchemeFromTree(getComponentTree());
	updateTabs();
	setSize(900, 600); // Update v5.6.31. Note : follows container size 800x500
}

CtrlrLuaMethodEditor::~CtrlrLuaMethodEditor() {
	deleteAndZero(methodEditArea);
	componentTree.removeListener(this);
	masterReference.clear();
	methodTree->deleteRootItem();
	deleteAndZero(methodTree);
	deleteAndZero(resizer);
}

void CtrlrLuaMethodEditor::paint(Graphics &g) {
	g.fillAll(Colours::lightgrey.brighter(0.2f));
}

TabbedComponent *CtrlrLuaMethodEditor::getTabs() {
	if (methodEditArea) {
		return (methodEditArea->getTabs());
	}

	return (nullptr);
}

void CtrlrLuaMethodEditor::valueTreePropertyChanged(ValueTree &treeWhosePropertyHasChanged,
													const Identifier &property) {

	if (property == Ids::luaMethodEditorSyntaxColors || property.toString().startsWith("syntaxColor_")) {
		CtrlrLuaMethodCodeEditorSettings::loadSharedSchemeFromTree(getComponentTree());
		updateTabs();
	} else if (property == Ids::luaMethodEditorFont || property == Ids::luaMethodEditorBgColour ||
			   property == Ids::luaMethodEditorLineNumbersColour ||
			   property == Ids::luaMethodEditorLineNumbersBgColour || property == Ids::luaMethodEditorFontColour) {
		for (int i = 0; i < methodEditArea->getTabs()->getNumTabs(); i++) {
			CtrlrLuaMethodCodeEditor *ed =
				dynamic_cast<CtrlrLuaMethodCodeEditor *>(methodEditArea->getTabs()->getTabContentComponent(i));
			if (ed != nullptr) {
				ed->setFontAndColour(owner.getCtrlrManagerOwner().getFontManager().getFontFromString(
										 componentTree.getProperty(Ids::luaMethodEditorFont)),
									 VAR2COLOUR(componentTree.getProperty(Ids::luaMethodEditorBgColour)));

				ed->getCodeComponent()->setColour(
					CodeEditorComponent::lineNumberTextId,
					VAR2COLOUR(componentTree.getProperty(Ids::luaMethodEditorLineNumbersColour)));

				ed->getCodeComponent()->setColour(
					CodeEditorComponent::lineNumberBackgroundId,
					VAR2COLOUR(componentTree.getProperty(Ids::luaMethodEditorLineNumbersBgColour)));

				ed->getCodeComponent()->setColour(
					CodeEditorComponent::defaultTextColourId,
					VAR2COLOUR(componentTree.getProperty(Ids::luaMethodEditorFontColour)));

				// ed->getCodeComponent()->setColour(0x1000440,
				// VAR2COLOUR(componentTree.getProperty(Ids::luaMethodEditorFontColour)));
			}
		}
	}
}

void CtrlrLuaMethodEditor::restoreState(const ValueTree &savedState) {
	restoreProperties(savedState, componentTree, nullptr);

	ScopedPointer<XmlElement> treeState(
		XmlDocument::parse(
			savedState.getProperty(Ids::luaMethodEditor).toString().upToLastOccurrenceOf(";", false, true))
			.release());

	if (treeState) {
		methodTree->restoreOpennessState(*treeState, true);
	}

	StringArray openedMethods;
	openedMethods.addTokens(
		savedState.getProperty(Ids::luaMethodEditor).toString().fromLastOccurrenceOf(";", false, true), ":", "");

	for (int i = 0; i < openedMethods.size(); i++) {
		setEditedMethod(Uuid(openedMethods[i]));
	}

	// 1. Sync shared scheme from restored tree
	CtrlrLuaMethodCodeEditorSettings::loadSharedSchemeFromTree(componentTree);

	// 2. Refresh open tabs to apply loaded scheme
	updateTabs();
}

void CtrlrLuaMethodEditor::updateRootItem() {
	if (methodTree->getRootItem()) {
		ScopedPointer<XmlElement> state(methodTree->getOpennessState(true).release());
		methodTree->deleteRootItem();
		methodTree->setRootItem(new CtrlrValueTreeEditorItem(
			*this, owner.getCtrlrLuaManager().getMethodManager().getManagerTree(), Ids::luaMethodName));
		if (state) {
			methodTree->restoreOpennessState(*state, false);
		}
	}
}

void CtrlrLuaMethodEditor::resized() {
	Component *comps[] = {methodTree, resizer, methodEditArea};
	layoutManager.layOutComponents(comps, 3, 0, 0, getWidth(), getHeight(), false, true);
}

bool CtrlrLuaMethodEditor::keyPressed(const KeyPress &key, Component *originatingComponent) {
	const auto modifiers = key.getModifiers();

	// Windows reports letters as uppercase, Linux/X11 as lowercase. Normalise.
	int code = key.getKeyCode();
	if (code > 0 && code < 128)
		code = (int)CharacterFunctions::toUpperCase((juce_wchar)code);

	String modifiersString;
	if (modifiers.isShiftDown())
		modifiersString << "Shift ";
	if (modifiers.isCtrlDown())
		modifiersString << "Ctrl ";
	if (modifiers.isAltDown())
		modifiersString << "Alt ";
	if (modifiers.isCommandDown())
		modifiersString << "Cmd ";

	_DBG("CtrlrLuaMethodEditor::keyPressed called. Key Code: " + String(key.getKeyCode()) +
		 ", Modifiers: " + modifiersString);

	auto *currentEditor = getCurrentEditor();
	int commandID = 0;

	if (modifiers.isCommandDown()) {
		if (code == 'S' && !modifiers.isShiftDown())
			commandID = LuaMethodEditorCommandIDs::fileSave;
		else if (code == 'S' && modifiers.isShiftDown())
			commandID = LuaMethodEditorCommandIDs::fileSaveAndCompile;
		else if (code == 'F' && !modifiers.isShiftDown()) {
			_DBG("Attempting to map Cmd+F to editSearch.");
			commandID = LuaMethodEditorCommandIDs::editSearch;
		} else if (code == 'R' && !modifiers.isShiftDown()) {
			_DBG("Attempting to map Cmd+R to editFindAndReplace.");
			commandID = LuaMethodEditorCommandIDs::editFindAndReplace;
		} else if (code == 'P') {
			_DBG("Attempting to map Cmd+P to editPreferences;.");
			commandID = LuaMethodEditorCommandIDs::editPreferences;
		} else if (code == 'W' && !modifiers.isShiftDown())
			commandID = LuaMethodEditorCommandIDs::fileCloseCurrentTab;
		else if (code == 'W' && modifiers.isShiftDown())
			commandID = LuaMethodEditorCommandIDs::fileCloseAllTabs;
		else if (code == 'D' && !modifiers.isShiftDown())
			commandID = LuaMethodEditorCommandIDs::editDuplicateLine;
		else if (code == 'G')
			commandID = LuaMethodEditorCommandIDs::editGoToLine;
		else if (code == '/' && !modifiers.isShiftDown())
			commandID = LuaMethodEditorCommandIDs::editSingleLineComment;
		else if (code == 'A' && modifiers.isShiftDown())
			commandID = LuaMethodEditorCommandIDs::editMultiLineComment;
	} else if (code == KeyPress::F7Key)
		commandID = LuaMethodEditorCommandIDs::fileSaveAndCompile;
	else if (code == KeyPress::F8Key)
		commandID = LuaMethodEditorCommandIDs::fileSaveAndCompileAll;

	if (commandID != 0) {
		ApplicationCommandTarget::InvocationInfo info(commandID);
		info.originatingComponent = originatingComponent;

		_DBG("Calling CtrlrEditor::perform with shortcut for ID: " + String(commandID));
		// This is the single, crucial line that needs to be updated.
		owner.getOwner().getEditor()->perform(info);
		return true;
	}

	if (methodEditArea) {
		if (methodEditArea->keyPressed(key, originatingComponent))
			return true;
	}

	return false;
}

void CtrlrLuaMethodEditor::highlightCode(const String &methodName, const int lineNumber) {
	CtrlrLuaMethod *method = setEditedMethod(methodName);

	if (method) {
		CtrlrLuaMethodCodeEditor *editor = getEditorForMethod(method);

		if (editor) {
			editor->gotoLine(lineNumber, true);
		}
	}
}

CtrlrLuaMethod *CtrlrLuaMethodEditor::setEditedMethod(const String &methodName) {
	CtrlrLuaMethod *method = getMethodManager().getMethodByName(methodName);
	if (method != nullptr) {
		return (setEditedMethod(method->getUuid()));
	}

	return (nullptr);
}

CtrlrLuaMethod *CtrlrLuaMethodEditor::setEditedMethod(const Uuid &methodUuid) {
	CtrlrLuaMethod *method = getMethodManager().getMethodByUuid(methodUuid);

	if (method != nullptr) {
		if (method->getCodeEditor() == nullptr) {
			/* the method is not yest beeing edited */
			createNewTab(method);
		} else {
			/* it looks like the method is edited, switch to the tab that has it */
			setCurrentTab(method);
		}

		return (method);
	}

	return (nullptr); // A method has been selected that's invalid
}

void CtrlrLuaMethodEditor::addNewMethod(ValueTree parentGroup) {
	// Allocate the custom AlertWindow on the heap
	auto wnd = std::make_shared<juce::AlertWindow>(METHOD_NEW, "", juce::AlertWindow::InfoIcon, this);

	wnd->addTextEditor("methodName", "myNewMethod", "Method name", false);
	wnd->addComboBox("templateList", getMethodManager().getTemplateList(), "Initialize from template");

	wnd->addButton("OK", 1, juce::KeyPress(juce::KeyPress::returnKey));
	wnd->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

	Component::SafePointer<CtrlrLuaMethodEditor> safeThis(this);

	// Launch non-blockingly
	wnd->enterModalState(true, juce::ModalCallbackFunction::create([safeThis, wnd, parentGroup](int result) {
							 if (safeThis == nullptr || result != 1)
								 return; // User cancelled or window closed

							 const String methodName = wnd->getTextEditorContents("methodName");

							 if (safeThis->getMethodManager().isValidMethodName(methodName)) {
								 String templateText;
								 if (auto *combo = wnd->getComboBoxComponent("templateList")) {
									 templateText = combo->getText();
								 }

								 const String initialCode =
									 safeThis->getMethodManager().getDefaultMethodCode(methodName, templateText);

								 safeThis->getMethodManager().addMethod(parentGroup, methodName, initialCode, "");
							 } else {
								 WARN("Invalid method name, please correct");
							 }

							 safeThis->updateRootItem();
							 safeThis->saveSettings();
						 }));
}
void CtrlrLuaMethodEditor::addNewTable(ValueTree parentGroup) {
	auto wnd = std::make_shared<juce::AlertWindow>("New Lua Table", "Create a new Lua table file",
												   juce::AlertWindow::InfoIcon, this);

	wnd->addTextEditor("tableName", "myTable", "Table name", false);

	// Optional table type preset selector
	StringArray tableTypes;
	tableTypes.add("Empty Table ({})");
	tableTypes.add("Key-Value Map ({ [1] = 'Value' })");
	tableTypes.add("2D Array / Grid");
	tableTypes.add("Class / Object with Metatable (__index & rawset)"); // <--- NEW OPTION
	wnd->addComboBox("tableType", tableTypes, "Table Template");

	wnd->addButton("OK", 1, juce::KeyPress(juce::KeyPress::returnKey));
	wnd->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

	Component::SafePointer<CtrlrLuaMethodEditor> safeThis(this);

	wnd->enterModalState(
		true, juce::ModalCallbackFunction::create([safeThis, wnd, parentGroup](int result) {
			if (safeThis == nullptr || result != 1)
				return;

			const String tableName = wnd->getTextEditorContents("tableName");

			if (safeThis->getMethodManager().isValidMethodName(tableName)) {
				int templateChoice = 1;
				if (auto *combo = wnd->getComboBoxComponent("tableType")) {
					templateChoice = combo->getSelectedId();
				}

				// Build initial Lua table code
				// Build initial Lua table code
				String initialCode;
				if (templateChoice == 2) {
					initialCode << tableName << " = {\n";
					initialCode << "    [0] = \"Default\",\n";
					initialCode << "    [1] = \"Option 1\",\n";
					initialCode << "    [2] = \"Option 2\"\n";
					initialCode << "}\n";
				} else if (templateChoice == 3) {
					initialCode << tableName << " = {\n";
					initialCode << "    { 0, 0, 0 },\n";
					initialCode << "    { 0, 0, 0 }\n";
					initialCode << "}\n";
				} else if (templateChoice == 4) { // <--- METATABLE / OOP BOILERPLATE
					initialCode << "-- ====================================================================\n";
					initialCode << "-- " << tableName << " Object / Metatable Definition\n";
					initialCode << "-- ====================================================================\n\n";
					initialCode << tableName << " = {}\n";
					initialCode << tableName << ".__index = " << tableName << "\n\n";

					initialCode << "-- Constructor\n";
					initialCode << "function " << tableName << ":new(initData)\n";
					initialCode << "    local instance = setmetatable({}, " << tableName << ")\n";
					initialCode << "    \n";
					initialCode << "    -- Safe raw initialization using rawset\n";
					initialCode << "    rawset(instance, \"id\", 1)\n";
					initialCode << "    rawset(instance, \"data\", initData or {})\n";
					initialCode << "    \n";
					initialCode << "    return instance\n";
					initialCode << "end\n\n";

					initialCode << "-- Safe Property Setter using rawset\n";
					initialCode << "function " << tableName << ":set(key, value)\n";
					initialCode << "    rawset(self, key, value)\n";
					initialCode << "end\n\n";

					initialCode << "-- Safe Property Getter using rawget\n";
					initialCode << "function " << tableName << ":get(key)\n";
					initialCode << "    return rawget(self, key)\n";
					initialCode << "end\n";
				} else {
					initialCode << tableName << " = {}\n";
				}

				// Register as a Lua file/method in the manager
				safeThis->getMethodManager().addMethod(parentGroup, tableName, initialCode, "");
			} else {
				WARN("Invalid table name, please correct");
			}

			safeThis->updateRootItem();
			safeThis->saveSettings();
		}));
}

void CtrlrLuaMethodEditor::addNewClass(ValueTree parentGroup) {
	auto wnd = std::make_shared<juce::AlertWindow>("New Lua Class", "Create a callable Lua class structure",
												   juce::AlertWindow::InfoIcon, this);

	wnd->addTextEditor("className", "MyClass", "Class name", false);

	StringArray classTypes;
	classTypes.add("Callable Factory Object (__call -> creates instance)");
	classTypes.add("Direct Callable Object (__call -> executes main logic)");
	classTypes.add("Base Inheritable Class (__index & constructor)");
	wnd->addComboBox("classType", classTypes, "Class Pattern");

	wnd->addButton("OK", 1, juce::KeyPress(juce::KeyPress::returnKey));
	wnd->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

	Component::SafePointer<CtrlrLuaMethodEditor> safeThis(this);

	wnd->enterModalState(
		true, juce::ModalCallbackFunction::create([safeThis, wnd, parentGroup](int result) {
			if (safeThis == nullptr || result != 1)
				return;

			// 1. Fetch whatever the user typed into the box (e.g. "myNewClass" or " myFilter ")
			String rawInputName = wnd->getTextEditorContents("className");

			// 2. Convert user input to PascalCase ("myNewClass" -> "MyNewClass")
			const String className = sanitizeClassName(rawInputName);

			if (safeThis->getMethodManager().isValidMethodName(className)) {
				int typeChoice = 1;
				if (auto *combo = wnd->getComboBoxComponent("classType")) {
					typeChoice = combo->getSelectedId();
				}

				String code;
				code << "-- ====================================================================\n";
				code << "-- " << className << " Class Definition\n";
				code << "-- ====================================================================\n\n";

				if (typeChoice == 1) {
					// 1. CALLABLE FACTORY: MyClass(args) creates a new instance automatically
					code << className << " = {}\n";
					code << className << ".__index = " << className << "\n\n";

					code << "-- Constructor\n";
					code << "function " << className << ":new(initValue)\n";
					code << "    local instance = setmetatable({}, " << className << ")\n";
					code << "    rawset(instance, \"value\", initValue or 0)\n";
					code << "    return instance\n";
					code << "end\n\n";

					code << "-- Make the class table callable as a factory constructor (e.g. local obj = " << className
						 << "(42))\n";
					code << "setmetatable(" << className << ", {\n";
					code << "    __call = function(cls, ...)\n";
					code << "        return cls:new(...)\n";
					code << "    end\n";
					code << "})\n\n";

					code << "-- Instance Methods\n";
					code << "function " << className << ":getValue()\n";
					code << "    return rawget(self, \"value\")\n";
					code << "end\n";

				} else if (typeChoice == 2) {
					// 2. DIRECT CALLABLE: Invoking MyClass(...) triggers main execution logic
					code << className << " = {}\n";
					code << className << ".__index = " << className << "\n\n";

					code << "-- Executed directly when calling " << className << "(...)\n";
					code << "setmetatable(" << className << ", {\n";
					code << "    __call = function(self, ...)\n";
					code << "        return self:execute(...)\n";
					code << "    end\n";
					code << "})\n\n";

					code << "function " << className << ":execute(...)\n";
					code << "    -- Add execution logic here\n";
					code << "    console(\"Executing " << className << " with args: \" .. tostring(...))\n";
					code << "end\n";

				} else {
					// 3. BASE INHERITABLE CLASS
					code << className << " = {}\n";
					code << className << ".__index = " << className << "\n\n";

					code << "function " << className << ":new(o)\n";
					code << "    o = o or {}\n";
					code << "    setmetatable(o, self)\n";
					code << "    self.__index = self\n";
					code << "    return o\n";
					code << "end\n";
				}

				safeThis->getMethodManager().addMethod(parentGroup, className, code, "");
			} else {
				WARN("Invalid class name, please correct");
			}

			safeThis->updateRootItem();
			safeThis->saveSettings();
		}));
}

void CtrlrLuaMethodEditor::addMethodFromFile(ValueTree parentGroup) {
	// See if group folder exists
	File groupFolder = owner.getLuaMethodGroupDir(parentGroup);
	if (groupFolder.exists() && groupFolder.isDirectory()) {
		lastBrowsedSourceDir = groupFolder;
	}

	bool useNative = (bool)owner.getCtrlrManagerOwner().getProperty(Ids::ctrlrNativeFileDialogs);

	Component::SafePointer<CtrlrLuaMethodEditor> safeThis(this);

	FC::openMultipleFilesAsync(
		"Select LUA files", lastBrowsedSourceDir, "*.lua", useNative,
		[safeThis, parentGroup](const Array<File> &results) {
			if (safeThis == nullptr || results.isEmpty())
				return;

			for (const auto &file : results) {
				String methodName = file.getFileNameWithoutExtension();
				bool nameOK = true;

				// --- CRASH PREVENTION: Validate method name before importing ---
				if (!safeThis->getMethodManager().isValidMethodName(methodName)) {
					nameOK = false;
					AW::showMessageBox(
						AW::Warning, "Invalid Method Name",
						"'" + methodName +
							"' is not a valid method name.\nMethod names must be valid Lua "
							"identifiers (cannot start with numbers or contain spaces/special characters).");
				}
				// -------------------------------------------------------------

				// Check that a method with that name does not already exist
				if (nameOK) {
					for (int j = 0; j < parentGroup.getNumChildren(); j++) {
						ValueTree child = parentGroup.getChild(j);
						if (child.hasType(Ids::luaMethod)) {
							if (methodName == child.getProperty(Ids::luaMethodName).toString()) {
								nameOK = false;
								AW::showMessageBox(AW::Warning, "Add Files",
												   "A method named '" + methodName +
													   "' already exists in this group, file will be ignored.");
								break;
							}
						}
					}
				}

				if (nameOK) {
					safeThis->getMethodManager().addMethodFromFile(parentGroup, file);
				}
			}

			safeThis->updateRootItem();
			safeThis->saveSettings();
		});
}

void CtrlrLuaMethodEditor::addNewGroup(ValueTree parentGroup) {
	auto *wnd = new AlertWindow(GROUP_NEW, "", AlertWindow::InfoIcon, this);
	wnd->addTextEditor("groupName", "New Group", "Group name", false);
	wnd->addButton("OK", 1, KeyPress(KeyPress::returnKey));
	wnd->addButton("Cancel", 0, KeyPress(KeyPress::escapeKey));

	// Modern async modal execution with automatic memory cleanup
	wnd->enterModalState(true, ModalCallbackFunction::create([this, parentGroup, wnd](int result) {
							 if (result == 1) { // User clicked OK
								 String groupName = wnd->getTextEditorContents("groupName");

								 if (parentGroup.hasType(Ids::luaMethodGroup)) {
									 getMethodManager().addGroup(groupName,
																 parentGroup.getProperty(Ids::uuid).toString());
								 } else {
									 getMethodManager().addGroup(groupName);
								 }

								 updateRootItem();
								 saveSettings();
							 }

							 // Delete the dynamically allocated AlertWindow instance
							 delete wnd;
						 }));
}

void CtrlrLuaMethodEditor::removeGroup(ValueTree parentGroup) {
	auto doRemove = [this, parentGroup]() {
		getMethodManager().removeGroup(parentGroup);
		updateRootItem();
		saveSettings();
	};

	if (parentGroup.getNumChildren() > 0) {
		String msg = "Remove group: " + parentGroup.getProperty(Ids::name).toString() + " ?";

		AW::showOkCancelAsyncSafe(AW::Question, "Remove Group", msg, [doRemove](int result) {
			if (result == 1) { // User clicked OK
				doRemove();
			}
		});
	} else {
		// No children, remove immediately
		doRemove();
	}
}

void CtrlrLuaMethodEditor::renameGroup(ValueTree parentGroup) {
	if (!parentGroup.isValid())
		return;

	// --- GUARD AGAINST RENAMING BUILT-IN GROUP ---
	String currentName = parentGroup.getProperty(Ids::name).toString();
	if (currentName == "Built-In" || (bool)parentGroup.getProperty("isReadOnly", false)) {
		AW::showMessageBox(AW::Warning, "Protected Group", "The Built-In system group cannot be renamed.");
		return;
	}
	// ---------------------------------------------

	auto *w = new AlertWindow("Rename group", "", AlertWindow::QuestionIcon, this);
	w->addTextEditor("name", currentName);
	w->addButton("OK", 1, KeyPress(KeyPress::returnKey));
	w->addButton("Cancel", 0, KeyPress(KeyPress::escapeKey));

	w->enterModalState(true, ModalCallbackFunction::create([this, parentGroup, w](int result) mutable {
						   if (result == 1) { // User clicked OK
							   parentGroup.setProperty(Ids::name, w->getTextEditorContents("name"), nullptr);
							   updateRootItem();
							   saveSettings();
						   }
						   delete w;
					   }));
}

CtrlrLuaMethodCodeEditor *CtrlrLuaMethodEditor::getCurrentEditor() {
	return (dynamic_cast<CtrlrLuaMethodCodeEditor *>(methodEditArea->getTabs()->getCurrentContentComponent()));
}

void CtrlrLuaMethodEditor::setPositionLabelText(const String &text) {}

CtrlrPanel &CtrlrLuaMethodEditor::getOwner() {
	return (owner);
}

CtrlrLuaMethodManager &CtrlrLuaMethodEditor::getMethodManager() {
	return (owner.getCtrlrLuaManager().getMethodManager());
}

void CtrlrLuaMethodEditor::itemChanged(ValueTree &itemTreeThatChanged) {}

void CtrlrLuaMethodEditor::closeCurrentTab() {
	closeTab(methodEditArea->getTabs()->getCurrentTabIndex(), [](bool /*closed*/) {
		// Optional: Add post-close logic here if needed
	});
}

#if JUCE_VERSION < 0x07000
/*
This while loop was written back when closeTab(0) returned a synchronous bool.
Now that closeTab is non-blocking and takes a callback,
calling if (!closeTab(0)) fails to compile because closeTab returns void.

Also, you can't use a standard while loop for closing tabs anymore.
If a tab has unsaved changes, the confirmation dialog will pop up
asynchronously while the loop continues running in the background,
causing a race condition or opening dozens of popups at once!*/

void CtrlrLuaMethodEditor::closeAllTabs() {
	CtrlrLuaMethodEditorTabs *tabs = methodEditArea->getTabs();
	while (tabs->getNumTabs() > 0) {
		if (!closeTab(0)) {
			break;
		}
	}
}
#else

void CtrlrLuaMethodEditor::closeAllTabs() {
	// Helper lambda to process tabs sequentially
	auto processNextTab = [this](auto self) -> void {
		CtrlrLuaMethodEditorTabs *tabs = methodEditArea->getTabs();

		if (tabs == nullptr || tabs->getNumTabs() == 0) {
			return; // All tabs closed!
		}

		// Attempt to close the first tab
		closeTab(0, [this, self](bool closed) {
			if (closed) {
				// If closed successfully, recursively call self to process the next tab
				self(self);
			}
			// If closed is false (user clicked Cancel), the chain stops naturally.
		});
	};

	// Kick off the loop with the first tab
	processNextTab(processNextTab);
}

#endif
void CtrlrLuaMethodEditor::closeTab(const int tabIndex, std::function<void(bool closed)> callback) {
	CtrlrLuaMethodCodeEditor *ed =
		dynamic_cast<CtrlrLuaMethodCodeEditor *>(methodEditArea->getTabs()->getTabContentComponent(tabIndex));

	// Helper lambda to perform tab removal & tab index adjustment
	auto doClose = [this, tabIndex, callback]() {
		int currentlySelectedTab = methodEditArea->getTabs()->getCurrentTabIndex();

		methodEditArea->getTabs()->removeTab(tabIndex);

		if (tabIndex == currentlySelectedTab) { // Closed selected tab => move to previous tab
			if (currentlySelectedTab > 0) {
				currentlySelectedTab = currentlySelectedTab - 1;
			}
		} else if (tabIndex < currentlySelectedTab) {
			currentlySelectedTab = currentlySelectedTab - 1;
		}

		methodEditArea->getTabs()->setCurrentTabIndex(currentlySelectedTab, false);
		saveSettings();

		if (callback)
			callback(true);
	};

	if (ed) {
		if (ed->getCodeDocument().hasChangedSinceSavePoint()) {
			// Asynchronous non-blocking confirmation dialog
			AW::showOkCancelAsyncSafe(AW::Question, "Unsaved Changes",
									  "There might be some unsaved changes, are you sure?",
									  [doClose, callback](int result) {
										  if (result == 1) { // User clicked OK
											  doClose();
										  } else { // User clicked Cancel
											  if (callback)
												  callback(false);
										  }
									  });
			return;
		}
	}

	// No unsaved changes (or no editor), close immediately
	doClose();
}

void CtrlrLuaMethodEditor::closeTabForMethod(const ValueTree &item) {
	if (methodEditArea != nullptr) {
		methodEditArea->closeTabWithMethod(item);
	}
}

void CtrlrLuaMethodEditor::canCloseWindow(std::function<void(bool canClose)> callback) {
	bool hasUnsavedChanges = false;
	CtrlrLuaMethodEditorTabs *tabs = methodEditArea->getTabs();
	CtrlrLuaMethodCodeEditor *ed;

	for (int i = 0; i < tabs->getNumTabs(); i++) {
		ed = dynamic_cast<CtrlrLuaMethodCodeEditor *>(methodEditArea->getTabs()->getTabContentComponent(i));
		if (ed) {
			if (ed->getCodeDocument().hasChangedSinceSavePoint()) {
				hasUnsavedChanges = true;
				break;
			}
		}
	}

	if (hasUnsavedChanges) {
		// AW helper with modern non-blocking popup
		AW::showYesNoCancelBox(AW::Question, "Save changes (" + getOwner().getName() + ")",
							   "There are unsaved changes in Lua code. Do you want to save them before closing?",
							   "Save",	  // Button 1
							   "Discard", // Button 2
							   "Cancel",  // Button 3
							   [this, callback](int ret) {
								   if (ret == 1) { // Save
									   saveAndCompilAllMethods();
									   if (callback)
										   callback(true);
								   } else if (ret == 2) { // Discard
									   if (callback)
										   callback(true);
								   } else { // Cancel (ret == 0)
									   if (callback)
										   callback(false);
								   }
							   });
		// No unsaved changes, proceed immediately
		if (callback)
			callback(true);
	}
}

void CtrlrLuaMethodEditor::updateTabs() {
	for (int i = 0; i < methodEditArea->getTabs()->getNumTabs(); i++) {
		CtrlrLuaMethodCodeEditor *ed =
			dynamic_cast<CtrlrLuaMethodCodeEditor *>(methodEditArea->getTabs()->getTabContentComponent(i));
		if (ed != nullptr) {
			if (ed->getMethod()) {
				if (ed->getMethod()->isValid()) {
					methodEditArea->getTabs()->setTabBackgroundColour(i, Colours::white);
				} else {
					methodEditArea->getTabs()->setTabBackgroundColour(i, Colours::red.brighter(0.6f));
				}
			}

			// Sync the custom syntax highlighting scheme across all tabs
			if (ed->getCodeComponent()) {
				ed->getCodeComponent()->setColourScheme(CtrlrLuaMethodCodeEditorSettings::getSharedScheme());
				ed->getCodeComponent()->repaint();
			}
		}
	}
}

void CtrlrLuaMethodEditor::tabChanged(CtrlrLuaMethodCodeEditor *codeEditor, const bool save, const bool recompile) {
	if (codeEditor == nullptr) {
		jassertfalse; // that's not nice
		return;
	}

	for (int i = 0; i < methodEditArea->getTabs()->getNumTabs(); i++) {
		if (methodEditArea->getTabs()->getTabContentComponent(i) == codeEditor) {
			const String n = methodEditArea->getTabs()->getTabNames()[i];

			if (codeEditor->getMethod()) {
				if (!n.endsWith("*")) {
					if (codeEditor->getMethod()->getName() != n) {
						/* the name of the method changed, update it */
						methodEditArea->getTabs()->setTabName(i, codeEditor->getMethod()->getName());
					}
				} else {
					if (codeEditor->getMethod()->getName() != n.substring(0, n.length() - 1)) {
						methodEditArea->getTabs()->setTabName(i, codeEditor->getMethod()->getName() + "*");
					}
				}
			}

			if (codeEditor->getCodeDocument().hasChangedSinceSavePoint()) {
				if (n.endsWith("*")) {
					return;
				} else {
					methodEditArea->getTabs()->setTabName(i, n + "*");
				}
			} else if (n.endsWith("*")) {
				methodEditArea->getTabs()->setTabName(i, n.substring(0, n.length() - 1));
			}
		}
	}

	if (codeEditor->getMethod() && (recompile || save)) {
		// methodEditArea->insertOutput (codeEditor->getMethod()->getLastError(), codeEditor->getMethod()->isValid() ?
		// Colours::green : Colours::red);
		methodEditArea->insertOutput(codeEditor->getMethod()->getLastError());
	}

	updateTabs();
}

void CtrlrLuaMethodEditor::setCurrentTab(CtrlrLuaMethod *methodToSetAsCurrent) {
	for (int i = 0; i < methodEditArea->getTabs()->getNumTabs(); i++) {
		if (methodEditArea->getTabs()->getTabContentComponent(i)) {
			CtrlrLuaMethodCodeEditor *editor =
				dynamic_cast<CtrlrLuaMethodCodeEditor *>(methodEditArea->getTabs()->getTabContentComponent(i));
			if (editor) {
				if (editor->getMethod() == methodToSetAsCurrent) {
					methodEditArea->getTabs()->setCurrentTabIndex(i);
					return;
				}
			}
		}
	}
}

CtrlrLuaMethodCodeEditor *CtrlrLuaMethodEditor::getEditorForMethod(CtrlrLuaMethod *method) {
	for (int i = 0; i < methodEditArea->getTabs()->getNumTabs(); i++) {
		if (methodEditArea->getTabs()->getTabContentComponent(i)) {
			CtrlrLuaMethodCodeEditor *editor =
				dynamic_cast<CtrlrLuaMethodCodeEditor *>(methodEditArea->getTabs()->getTabContentComponent(i));
			if (editor) {
				if (editor->getMethod() == method)
					return (editor);
			}
		}
	}
	return (nullptr);
}

void CtrlrLuaMethodEditor::createNewTab(CtrlrLuaMethod *method) {
	if (method == nullptr) {
		jassertfalse; // don't do that
		return;
	}

	CtrlrLuaMethodCodeEditor *methodEditor = new CtrlrLuaMethodCodeEditor(*this, method, sharedSearchTabsValue);
	methodEditor->addKeyListener(this);
	methodEditArea->getTabs()->addTab(method->getName(), Colours::white, methodEditor, true, -1);
	methodEditArea->getTabs()->setCurrentTabIndex(methodEditArea->getTabs()->getNumTabs() - 1, true);
	saveSettings(); // save settings
}
void CtrlrLuaMethodEditor::saveSettings() {
	String settings;
	StringArray openedMethod;

	for (int i = 0; i < methodEditArea->getTabs()->getNumTabs(); i++) {
		CtrlrLuaMethodCodeEditor *ed =
			dynamic_cast<CtrlrLuaMethodCodeEditor *>(methodEditArea->getTabs()->getTabContentComponent(i));
		if (ed != nullptr) {
			if (ed->getMethod()) {
				openedMethod.add(ed->getMethod()->getUuid().toString());
			}
		}
	}

	if (methodTree->getRootItem()) {
		// JUCE 6/7/8: getOpennessState returns a std::unique_ptr<XmlElement>
		std::unique_ptr<XmlElement> treeState = methodTree->getOpennessState(true);

		if (treeState != nullptr) {
			settings << treeState->createDocument("");
			settings << ";";
		}

		settings << openedMethod.joinIntoString(":");
		componentTree.setProperty(Ids::luaMethodEditor, settings, nullptr);
	}
}

// Value tree GUI stuff
const String CtrlrLuaMethodEditor::getUniqueName(const ValueTree &item) const {
	if (item.hasType(Ids::luaMethod)) {
		return (item.getProperty(Ids::luaMethodName).toString());
	}
	if (item.hasType(Ids::luaMethodGroup)) {
		return (item.getProperty(Ids::name).toString());
	}
	if (item.hasType(Ids::luaManagerMethods)) {
		return ("LUA");
	}

	return ("Unknown");
}

const AttributedString CtrlrLuaMethodEditor::getDisplayString(const ValueTree &item) const {
    AttributedString str;

    Font fNormal = Font(12.0f, Font::plain);
    Font fMedium = Font(14.0f, Font::plain);
    Font fSmall = Font(10.0f, Font::plain);
    Font fSmallItalic = Font(10.0f, Font::italic);

    // Common read-only check for methods and groups
    bool isReadOnly = (bool)item.getProperty("isReadOnly", false);

    if (item.getType() == Ids::luaMethod) {
        Colour text;

        // Check if parent group is Built-In as a fallback
        ValueTree parentGroup = item.getParent();
        if (parentGroup.isValid() && parentGroup.getProperty(Ids::luaMethodGroup).toString() == "Built-In") {
            isReadOnly = true;
        }

        if (isReadOnly)
            text = Colours::grey; // Muted color for system/built-in methods
        else if ((bool)item.getProperty(Ids::luaMethodValid) == false)
            text = Colours::red;
        else
            text = Colours::black;

        str.append(item.getProperty(Ids::luaMethodName).toString() + "\n", fNormal, text);

        if ((int)item.getProperty(Ids::luaMethodSource) == CtrlrLuaMethod::codeInFile) {
            str.append(File::descriptionOfSizeInBytes(owner.getLuaMethodSourceFile(&item).getSize()), fSmallItalic,
                       text.brighter(0.2f));
        } else {
            str.append(File::descriptionOfSizeInBytes(item.getProperty(Ids::luaMethodCode).toString().length()), fSmall,
                       text.brighter(0.2f));
        }

        str.setJustification(Justification::left);
    }

    if (item.getType() == Ids::luaMethodGroup) {
        String groupName = item.getProperty(Ids::name).toString();
        if (groupName == "Built-In") {
            isReadOnly = true;
        }

        Colour groupColor = isReadOnly ? Colours::grey : Colours::black;
        Colour countColor = isReadOnly ? Colours::grey : Colours::darkgrey;

        str.append(groupName, fMedium, groupColor);
        str.append(" [" + String(item.getNumChildren()) + "]", fSmall, countColor);

        str.setJustification(Justification::left);
    }

    if (item.getType() == Ids::luaManagerMethods) {
        str.append("LUA", fNormal.boldened(), Colours::black);
        str.setJustification(Justification::left);
    }

    return (str);
}

const Font CtrlrLuaMethodEditor::getItemFont(const ValueTree &item) const {
	if (item.hasType(Ids::luaManagerMethods) || item.hasType(Ids::luaMethodGroup)) {
		return (Font(14.0, Font::bold));
	}

	return (Font(12.0f, Font::plain));
}

Drawable *CtrlrLuaMethodEditor::getIconForItem(const ValueTree &item) const {
	//DBG("CALL getIconForItem: " + item.getType().toString() + " - " + item.getProperty(Ids::name).toString());
	if (item.hasType(Ids::luaMethod)) {
		if ((int)item.getProperty(Ids::luaMethodSource) == (int)CtrlrLuaMethod::codeInProperty) {
			return gui::createDrawable(BIN2STR(cog_svg));
		}

		if ((int)item.getProperty(Ids::luaMethodSource) == (int)CtrlrLuaMethod::codeInFile) {
			if (owner.getLuaMethodSourceFile(&item).existsAsFile()) {
				const bool externalOn = (bool)owner.getProperty(Ids::ctrlrLuaExternalEditorEnabled);
				if (!externalOn) {
					return gui::createDrawable(BIN2STR(file_svg));
				} else {
					return gui::createDrawable(BIN2STR(link_svg));
				}
			} else {
				return gui::createDrawable(BIN2STR(radio_svg));
			}
		}
	} else if (item.hasType(Ids::luaMethodGroup)) {
		return gui::createDrawable(BIN2STR(folder_svg));
	} else if (item.hasType(Ids::luaManagerMethods)) {
		return gui::createDrawable(BIN2STR(folder_open_svg));
	}

	return gui::createDrawable(BIN2STR(radio_svg));
}

void CtrlrLuaMethodEditor::itemClicked(const MouseEvent &e, ValueTree &item) {
	const bool externalOn = (bool)owner.getProperty(Ids::ctrlrLuaExternalEditorEnabled);
	if (!e.mods.isPopupMenu())
		return;

	if (item.hasType(Ids::luaManagerMethods) || item.hasType(Ids::luaMethodGroup)) {
		PopupMenu m;
		m.addSectionHeader("Group operations");
		m.addItem(1, "Add method");
		m.addItem(10, "Add table");
		m.addItem(11, "Add class");
		m.addItem(2, "Add files");
		m.addItem(3, "Add group");
		m.addSeparator();

		bool isMethodGroup = item.hasType(Ids::luaMethodGroup);
		if (isMethodGroup) {
			m.addItem(4, "Remove group");
			m.addItem(5, "Rename group");
		} else {
			m.addItem(4, "Convert to files...");
		}

		m.addSeparator();
		m.addItem(6, "Sort by name");
		m.addItem(7, "Sort by size");
		if (externalOn)
		m.addItem(15, "Scan workspace for new files");

		juce::Point<int> screenPt = e.getEventRelativeTo(this).getMouseDownScreenPosition();
		if (screenPt.x == 0 && screenPt.y == 0) {
			screenPt = juce::Desktop::getInstance().getMousePosition();
		}

		juce::Rectangle<int> clickArea(screenPt.x, screenPt.y, 1, 1);

		PU::showMenuAsyncAtArea(m, clickArea, this, [this, item, isMethodGroup](int ret) {
			if (ret == 1) {
				addNewMethod(item);
			} else if (ret == 2) {
				addMethodFromFile(item);
			} else if (ret == 10) {
				addNewTable(item);
			} else if (ret == 11) {
				addNewClass(item);
			} else if (ret == 3) {
				addNewGroup(item);
			} else if (ret == 4) {
				if (isMethodGroup) {
					removeGroup(item);
				} else {
					convertToFiles();
				}
			} else if (ret == 5) {
				renameGroup(item);
			} else if (ret == 6) {
				ChildSorter sorter(true, *this);
				getMethodManager().getManagerTree().sort(sorter, nullptr, false);
				triggerAsyncUpdate();
			} else if (ret == 7) {
				ChildSorter sorter(false, *this);
				getMethodManager().getManagerTree().sort(sorter, nullptr, false);
				triggerAsyncUpdate();
			} else if (ret == 15) {
				owner.getCtrlrLuaManager().scanAndImportNewFilesFromWorkspace();
			}
		});
	} else if (item.hasType(Ids::luaMethod)) {
		PopupMenu m;
		m.addSectionHeader("Method " + item.getProperty(Ids::luaMethodName).toString());

		// --- External Editor File Menu Options ---
		CtrlrPanel *panel = &owner;
		if (panel != nullptr) {
			bool isEnabled = (bool)panel->getProperty(Ids::ctrlrLuaExternalEditorEnabled);
			if (isEnabled) {
				juce::File methodFile = owner.getLuaMethodSourceFile(&item);
				if (methodFile.existsAsFile()) {
					String revealText = "Reveal in File Manager";
#if JUCE_MAC
					revealText = "Reveal in Finder";
#elif JUCE_WINDOWS
					revealText = "Reveal in Explorer";
#endif
					m.addItem(13, revealText);
				} else {
					m.addItem(12, "Locate file on disk");
				}
			}
		}

		// --- REMOVE METHOD OPTION (Protected for Built-In/Read-Only items) ---
		bool isReadOnly = (bool)item.getProperty("isReadOnly", false);
		ValueTree parentGroup = item.getParent();
		bool isBuiltInGroup =
			(parentGroup.isValid() && parentGroup.getProperty(Ids::luaMethodGroup).toString() == "Built-In");

		if (!isReadOnly && !isBuiltInGroup) {
			m.addSeparator();
			m.addItem(2, "Remove method");
		}
		// -------------------------------------------------------------------

		juce::Point<int> screenPt = e.getEventRelativeTo(this).getMouseDownScreenPosition();
		if (screenPt.x == 0 && screenPt.y == 0) {
			screenPt = juce::Desktop::getInstance().getMousePosition();
		}

		juce::Rectangle<int> clickArea(screenPt.x, screenPt.y, 1, 1);

		PU::showMenuAsyncAtArea(m, clickArea, this, [this, item](int ret) {
			if (ret == 2) {
				// Confirm and remove method safely
				AW::showOkCancelAsyncSafe(
					AW::Question, "Confirm Deletion", "Delete the selected method?", [this, item](int result) {
						if (result == 1) {
							if (methodEditArea != nullptr) {
								methodEditArea->closeTabWithMethod(item);
							}
							getMethodManager().removeMethod(item.getProperty(Ids::uuid).toString());
							updateRootItem();
							saveSettings();
						}
					});
			} else if (ret == 12 || ret == 13) {
				juce::File methodFile = owner.getLuaMethodSourceFile(&item);
				if (methodFile.existsAsFile()) {
					methodFile.revealToUser();
				}
			}
		});
	}
}

void CtrlrLuaMethodEditor::itemDoubleClicked(const MouseEvent &e, ValueTree &item) {
	setEditedMethod(Uuid(item.getProperty(Ids::uuid).toString()));
}

const bool CtrlrLuaMethodEditor::renameItem(const ValueTree &item, const String &newName) const {
	return (true);
}

const bool CtrlrLuaMethodEditor::canBeRenamed(const ValueTree &item) const {
	if (item.getType() == Ids::luaMethod &&
		((int)item.getProperty(Ids::luaMethodSource) == CtrlrLuaMethod::codeInProperty)) {
		return (true);
	}

	if (item.getType() == Ids::luaMethodGroup) {
		return (true);
	}

	return (false);
}

const bool
CtrlrLuaMethodEditor::isInterestedInDragSource(const ValueTree &item,
											   const DragAndDropTarget::SourceDetails &dragSourceDetails) const {
	if (item.hasType(Ids::luaMethodGroup) || item.hasType(Ids::luaManagerMethods)) {
		return (true);
	}

	return (false);
}

var CtrlrLuaMethodEditor::getDragSourceDescription(Array<ValueTree> &selectedTreeItems) {
	String returnValue;

	for (int i = 0; i < methodTree->getNumSelectedItems(); i++) {
		CtrlrValueTreeEditorItem *item = dynamic_cast<CtrlrValueTreeEditorItem *>(methodTree->getSelectedItem(i));

		if (item != nullptr) {
			returnValue << item->getItemIdentifierString() + ";";
		}
	}

	return (returnValue);
}

void CtrlrLuaMethodEditor::itemDropped(ValueTree &targetItem, const DragAndDropTarget::SourceDetails &dragSourceDetails,
									   int insertIndex) {
	//DBG("drop target=" + targetItem.getType().toString() + " idx=" + String(insertIndex));

	if (!(targetItem.hasType(Ids::luaMethodGroup) || targetItem.hasType(Ids::luaManagerMethods))) {
		return;
	}

	StringArray ar;
	ar.addTokens(dragSourceDetails.description.toString(), ";", "\"'");
	ar.removeEmptyStrings();

	// 1. Resolve everything first, before the tree is modified
	Array<ValueTree> itemsToMove;

	for (const auto &id : ar) {
		auto *sourceItem = dynamic_cast<CtrlrValueTreeEditorItem *>(methodTree->findItemFromIdentifierString(id));

		if (sourceItem == nullptr) {
		//	DBG("itemDropped: no item for id '" + id + "'");
			continue;
		}

		ValueTree child = sourceItem->getTree();

		// Never drop a group onto itself or into one of its own descendants
		if (child == targetItem || targetItem.isAChildOf(child)) {
			continue;
		}

		itemsToMove.addIfNotAlreadyThere(child);
	}

	if (itemsToMove.isEmpty()) {
		return;
	}

	// 2. Move them, honouring the drop position (negative index = append)
	int index = insertIndex;

	for (auto &child : itemsToMove) {
		ValueTree parent = child.getParent();

		if (parent == targetItem) {
			// Reorder inside the same group
			const int from = targetItem.indexOf(child);

			if (index < 0) {
				targetItem.moveChild(from, -1, nullptr);
			} else {
				const bool movesDown = from < index;
				targetItem.moveChild(from, movesDown ? index - 1 : index, nullptr);

				if (!movesDown) {
					++index;
				}
			}
		} else {
			// Move to a different group
			if (parent.isValid()) {
				parent.removeChild(child, nullptr);
			}

			targetItem.addChild(child, index, nullptr);

			if (index >= 0) {
				++index;
			}
		}
	}

	triggerAsyncUpdate();
}

void CtrlrLuaMethodEditor::handleAsyncUpdate() {
	updateRootItem();
}

ChildSorter::ChildSorter(const bool _sortByName, CtrlrLuaMethodEditor &_parent)
	: sortByName(_sortByName), parent(_parent) {}

int ChildSorter::compareElements(ValueTree first, ValueTree second) {
	if (sortByName) {
		return (first.getProperty(Ids::luaMethodName)
					.toString()
					.compareNatural(second.getProperty(Ids::luaMethodName).toString()));
	} else {
		int firstSize, secondSize;

		if ((int)first.getProperty(Ids::luaMethodSource) == CtrlrLuaMethod::codeInFile) {
			firstSize = parent.getOwner().getLuaMethodSourceFile(&first).getSize();
		} else {
			firstSize = first.getProperty(Ids::luaMethodCode).toString().length();
		}

		if ((int)second.getProperty(Ids::luaMethodSource) == CtrlrLuaMethod::codeInFile) {
			secondSize = parent.getOwner().getLuaMethodSourceFile(&second).getSize();
		} else {
			secondSize = second.getProperty(Ids::luaMethodCode).toString().length();
		}

		if (firstSize > secondSize) {
			return (-1);
		} else {
			return (1);
		}
	}
}

StringArray CtrlrLuaMethodEditor::getMenuBarNames() {
	const char *const names[] = {
		"File", "Edit",
		nullptr}; // Removed 5.6.34. Help is now useless since we have the shortcuts displayed in the menu items.
				  // nullptr is mandatory to tell the process to stop the at the last member of array.
	return StringArray(names);
}

PopupMenu CtrlrLuaMethodEditor::getMenuForIndex(int topLevelMenuIndex, const String &menuName) {
	// Make sure your command manager is available before trying to use it.
	auto *commandManager = &owner.getCtrlrManagerOwner().getCommandManager();

	PopupMenu menu;

	if (commandManager == nullptr) {
		// The command manager is not available.
		// You should put the original code back here using `menu.addItem()`
		// so that the menu works even if the command manager is not available.
		// I'll provide an example below.

		// This is a temporary fix to get your menus working again:
		if (topLevelMenuIndex == 0) // File Menu
		{
			menu.addItem(LuaMethodEditorCommandIDs::fileSave, "Save");
			// ... all the other original addItem() calls
		} else if (topLevelMenuIndex == 1) // Edit Menu
		{
			menu.addItem(LuaMethodEditorCommandIDs::editSearch, "Search");
			// ... all the other original addItem() calls
		}
		return menu;
	}

	// This is the correct, permanent solution that uses the command manager.
	// Assuming 'commandManager' is now a valid pointer.
	if (topLevelMenuIndex == 0) // File Menu
	{
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::fileSave);
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::fileSaveAndCompile);
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::fileSaveAndCompileAll);
		menu.addSeparator();
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::fileCloseCurrentTab);
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::fileCloseAllTabs);
		menu.addSeparator();
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::fileConvertToFiles);
		menu.addSeparator();
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::fileClose);
	} else if (topLevelMenuIndex == 1) // Edit Menu
	{
		// Existing Edit commands
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::editSearch);
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::editFindAndReplace);
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::editConsole);
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::editClearOutput);
		menu.addSeparator();
		// Adding the new commands with their shortcuts
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::editSingleLineComment);
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::editMultiLineComment);
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::editDuplicateLine);
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::editGoToLine);
		menu.addSeparator();
		menu.addCommandItem(commandManager, LuaMethodEditorCommandIDs::editPreferences);
	}

	// The previous section for "Key Commands" (topLevelMenuIndex == 2)
	// is now obsolete and can be safely removed, as the shortcuts will
	// automatically be displayed next to their commands in the main menus.

	return menu;
}

void CtrlrLuaMethodEditor::menuItemSelected(int menuItemID, int topLevelMenuIndex) // Updated v5.6.34.
{
	// This function should be empty or handle only menu items NOT registered with the ApplicationCommandManager.
	// The command manager will handle the rest.
	switch (menuItemID) {
	case LuaMethodEditorCommandIDs::fileClose: {
		// This close handle seems to be doing some custom modal state handling,
		// so it may be necessary to keep it here.
		if (isCurrentlyModal())
			exitModalState(-1);
		canCloseWindow([this](bool canClose) {
			if (canClose) {
				owner.getWindowManager().toggle(CtrlrPanelWindowManager::LuaMethodEditor, false);
			}
		});
	} break;

	// All other command IDs (save, compile, search, etc.) should be handled by the
	// performLuaEditorCommand function and NOT here.
	default:
		break;
	}
}

void CtrlrLuaMethodEditor::saveAndCompilAllMethods() {
	for (int i = 0; i < getTabs()->getNumTabs(); i++) {
		CtrlrLuaMethodCodeEditor *ed = dynamic_cast<CtrlrLuaMethodCodeEditor *>(getTabs()->getTabContentComponent(i));

		if (ed) {
			ed->saveAndCompileDocument();
		}
	}
}

void CtrlrLuaMethodEditor::convertToFiles() {
	const String location = owner.getPanelLuaDirPath();

	AW::showOkCancelAsyncSafe(AW::Question, "Convert to files",
							  "Do you want to convert all Lua methods to files (location=" + location + ")?",
							  [this, location](int confirm) {
								  if (confirm != 1) { // User clicked "No" or closed dialog
									  return;
								  }

								  Result res = owner.convertLuaMethodsToFiles(location);

								  if (res.wasOk()) {
									  owner.luaManagerChanged();
									  triggerAsyncUpdate();
								  } else {
									  AW::showWarning("Convert to files", "Failed to convert Lua methods to files.\n" +
																			  res.getErrorMessage());
								  }
							  });
}

ValueTree &CtrlrLuaMethodEditor::getComponentTree() {
	return (componentTree);
}

CtrlrLuaMethodEditArea *CtrlrLuaMethodEditor::getMethodEditArea() {
	return (methodEditArea);
}

void CtrlrLuaMethodEditor::searchResultClicked(const String &methodName, const int lineNumber,
											   const int resultPositionStart, const int resultPositionEnd) {
	//    _DBG("CtrlrLuaMethodEditor::searchResultClicked");
	//    _DBG("\t"+methodName+" ln:"+STR(lineNumber)+" s:"+STR(resultPositionStart)+" e:"+STR(resultPositionEnd));

	CtrlrLuaMethod *method = getMethodManager().getMethodByName(methodName);
	if (method != nullptr) {
		setEditedMethod(method->getUuid());

		if (method->getCodeEditor()) {
			CodeEditorComponent *ed = method->getCodeEditor()->getCodeComponent();
			CodeDocument &doc = method->getCodeEditor()->getCodeDocument();
			if (ed) {
				ed->selectRegion(CodeDocument::Position(doc, resultPositionStart),
								 CodeDocument::Position(doc, resultPositionEnd));
			}
		}
	}
}
void CtrlrLuaMethodEditor::setOpenSearchTabsEnabled(bool shouldOpen) {
	openSearchTabsEnabledState = shouldOpen;
}

bool CtrlrLuaMethodEditor::getOpenSearchTabsEnabled() const {
	return openSearchTabsEnabledState;
}
void CtrlrLuaMethodEditor::insertRawDebuggerOutput (const String &output)
{
    // the hook can fire off the message thread; JUCE components may only be touched on it
    if (! MessageManager::getInstance()->isThisTheMessageThread())
    {
        Component::SafePointer<CtrlrLuaMethodEditor> safe (this);
        MessageManager::callAsync ([safe, output]
        {
            if (safe != nullptr)
                safe->insertRawDebuggerOutput (output);
        });
        return;
    }

    // bring the Debugger tab to the front whenever the script pauses
    if (auto *p = getDebuggerPrompt (output.contains ("Paused at")))
        p->insertRawDebuggerOutput (output);
}

static TreeViewItem *findChildItemForValueTree(TreeViewItem *parentItem, const ValueTree &targetTree) {
	if (parentItem == nullptr || !targetTree.isValid())
		return nullptr;

	// Ensure children are populated before scanning them
	if (!parentItem->isOpen())
		parentItem->setOpen(true);

	for (int i = 0; i < parentItem->getNumSubItems(); ++i) {
		TreeViewItem *child = parentItem->getSubItem(i);
		if (auto *editorItem = dynamic_cast<CtrlrValueTreeEditorItem *>(child)) {
			if (editorItem->getTree() == targetTree)
				return child;
		}
	}

	return nullptr;
}

void CtrlrLuaMethodEditor::revealMethodInTree(CtrlrLuaMethod *method) {
	if (method == nullptr || methodTree == nullptr)
		return;

	TreeViewItem *rootItem = methodTree->getRootItem();
	auto *rootEditorItem = dynamic_cast<CtrlrValueTreeEditorItem *>(rootItem);
	if (rootItem == nullptr || rootEditorItem == nullptr)
		return;

	const ValueTree rootTree = rootEditorItem->getTree(); // <-- match your ValueTree getter
	ValueTree current = method->getMethodTree();
	if (!current.isValid() || !rootTree.isValid())
		return;

	// 1. Build the path from targetTree up to rootTree
	Array<ValueTree> pathFromTargetToRoot;
	while (current.isValid()) {
		pathFromTargetToRoot.add(current);
		if (current == rootTree)
			break;
		current = current.getParent();
	}

	if (pathFromTargetToRoot.getLast() != rootTree)
		return; // Target isn't under this tree root

	// 2. Walk top-down from root, opening ONLY the folders on this exact path
	TreeViewItem *currentItem = rootItem;
	rootItem->setOpen(true);

	for (int i = pathFromTargetToRoot.size() - 2; i >= 0; --i) {
		TreeViewItem *nextItem = findChildItemForValueTree(currentItem, pathFromTargetToRoot[i]);
		if (nextItem == nullptr)
			return;

		// If this node is an intermediate folder (not the final method leaf), unfold it
		if (i > 0)
			nextItem->setOpen(true);

		currentItem = nextItem;
	}

	// 3. Select the method item and scroll the tree to bring it into view
	currentItem->setSelected(true, true);
	methodTree->scrollToKeepItemVisible(currentItem);
}

CtrlrLuaMethodCodeEditor *CtrlrLuaMethodEditor::openAndFocusMethodEditor (const juce::String &methodName)
{
    if (methodName.isEmpty())
        return nullptr;
DBG("CtrlrLuaMethodEditor::openAndFocusMethodEditor: " + methodName);
    CtrlrLuaMethodManager &methodMgr = getMethodManager();
    for (int i = 0; i < methodMgr.getNumMethods(); ++i)
    {
        CtrlrLuaMethod *m = methodMgr.getMethodByIndex (i);
        if (m != nullptr && m->getName() == methodName)
        {
            if (m->getCodeEditor() == nullptr)
            {
                createNewTab (m);
            }

            setCurrentTab (m);
            return m->getCodeEditor();
        }
    }

    return nullptr;
}