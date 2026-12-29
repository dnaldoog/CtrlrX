[&lArr; back to release page](https://github.com/dnaldoog/CtrlrX/releases)

### CtrlrX v8.0.97 12/29/2026
- Reverted to C++17 to match upstream
- *FIX*: Deleting a slider overwrote TextButton colours in the shared LookAndFeel.
setLookAndFeel(nullptr) in ~CtrlrModulator triggered lookAndFeelChanged(),
which wrote through getLookAndFeel(). In the affected panel
buttonOnColourId became transparent, hiding the Modulator List selection
until Ctrlr was restarted.

#### Sliders (CtrlrSlider, CtrlrFixedSlider, CtrlrSliderInternal)
- Set button colours on the slider itself, not on the LookAndFeel
- Copy those colours to the inc/dec buttons when they are recreated

#### Modulator List (CtrlrPanelModulatorList)
- Defer refresh in modulatorRemoved(), which runs before the delete
- Don't call refresh() from refreshComponentForCell()
- Remove the setModel(nullptr) workaround in refresh()
- Snapshot the selected modulators before deleting them
- Guard against null modulators and components on selection

#### Debug asserts
- CtrlrPropertyComponent: don't look up textWhenEditingColourId, which
  is not registered by every LookAndFeel
- CtrlrValueMap::fillCombo: skip items with empty names
- https://github.com/dnaldoog/CtrlrX/commit/5b56649dff239d3de75240717d73d99bbf590dbb

### CtrlrX v8.0.96 12/27/2026

- *ADDON*: Adds right click "Send to layer" in Modulator List
- https://github.com/dnaldoog/CtrlrX/commit/b67498deba781a764ea9d7d0eb98f19d0ee071f8

### CtrlrX v8.0.95.2 12/10/2026

- *FIX*:  Disabled `if ((bool)owner.getOwnerPanel().getEditor()->getProperty(Ids::uiPanelEditMode) == true)`
- *FIX*: Third column in Resources editor is now sortable by *Type*
- https://github.com/dnaldoog/CtrlrX/commit/bdc3c3aedd1b757a92c80667cb00a91f783b0f2a

### CtrlrX v8.0.95.1 12/09/2026
- *FIX*:  Change LuaMinify to preserve comments
- *FIX*: Fixed: Dragging methods between groups in the Lua editor now works
reliably wherever the insertion marker is shown, and methods can be
reordered within a group.
- https://github.com/dnaldoog/CtrlrX/commit/56661d7d8e320c82aeb7e7f1f42b8cadad5a503d

### CtrlrX v8.0.95 12/09/2026

- *FIX*:  Close the Lua editor tab and refresh the method tree on every method delete

    Deleting a method from the property editor left its tab open in the Lua
    editor and the method tree stale. The tab held code for a method whose
    tree node, CtrlrLuaMethod object and external .lua file were already
    gone, so it could not be saved safely and risked a dangling pointer.

- *FIX*:     - CtrlrLuaMethodManager::removeMethod() now resets every LuaMethod-typed
      property that held the method's name to COMBO_NONE_ITEM, before the node
      is removed. 

- *FIX*: Replaced custom LuaTidy CPP implementation with [LuaMinify](https://github.com/stravant/LuaMinify)
- https://github.com/dnaldoog/CtrlrX/commit/97ade8b752ceb2e71726a362fb908bda28fc7f0a
- https://github.com/dnaldoog/CtrlrX/commit/3ad11f70410febbc607b9b5a8dc579a4f0c777ac
- https://github.com/dnaldoog/CtrlrX/commit/086d13371837adc50f5e6d58f02bad62a9b962bb

### CtrlrX v8.0.94 12/08/2026

- *ADDON*: When a function is registered with right click over definition, we can "Go to Definition" at the call site.
- *ADDON*: Basic Lua Tidy on right click.
- https://github.com/dnaldoog/CtrlrX/commit/97f2f995568a35b612494e0da7aaa93120af4d5e


### CtrlrX v8.0.93 12/04/2026

- *FIX*:
* **MIDI Device Refresh Crash:** Fixed a crash that occurred when changing a panel's MIDI Input, Output, or Controller device (e.g., switching to `-- None`) after running **MIDI -> Refresh MIDI devices**. Open panels now safely detach and re-attach their active device assignments during device re-enumeration.
- https://github.com/damiensellier/CtrlrX/issues/239#issuecomment-7411787092
- https://github.com/dnaldoog/CtrlrX/commit/48a37e43fe55e130ccb1621085e2a504d19f2331

### CtrlrX v8.0.92 12/04/2026

- *FIX*: Removed duplicates from CtrlrLuaApiLookup.cpp  Close missing ()
- Re-parsed Code base for greater accuracy as original map was parsed from xml file
- Edited vague binding definitions
- https://github.com/dnaldoog/CtrlrX/commit/2ae7dd6c0258590e5826f30be53d045263a4dd5a

### CtrlrX v8.0.91 12/03/2026

- *FIX*: Linux: Lua editor keyboard shortcuts (Save, Find, Duplicate Line, Go to Line, comments, etc.) now work. Find and Replace is bound to Ctrl+R, and Toggle Multi-Line Comment uses Ctrl+Shift+A on Linux.
- https://github.com/dnaldoog/CtrlrX/commit/ad1e180a79a614c3e98017f15d49543ef9b28283
- *FIX*: Lua editor autocomplete: fix variable-to-class resolution and prevent crash on alias cycles
- Resolve only against text before the caret, so `m:` above `m=Other()` no longer picks up a later assignment
- Match assignments on whole identifiers with any spacing around '=' (m=Foo(), m= Foo(), local m =Foo()); no longer matches the tail of other names like `item =`, and ignores '=='
- Add recursion depth limit to getClassNameForVariable() to stop a stack overflow on cycles such as `a=b` / `b=a`
- *FIX*: If you declare m=MemoryBlock() and then m=Other() later, m: or m. before m:Other() will still autocomplete. m: or m. will not autocomplete after m:Other()
- https://github.com/dnaldoog/CtrlrX/commit/763a251a4aa454bf0b65bc0d4d71dd0d024855f3

### CtrlrX v8.0.90 11/29/2026

- *FIX*: left mouse down in CtrlrModulator list not working after engaging fuzzy search
- Add Path::addRectangle to API lookup 	`addRoundedRectangle (Rectangle< ValueType > rectangle, float cornerSizeX, float cornerSizeY)`
- https://github.com/dnaldoog/CtrlrX/commit/288ae2f50fb9d6e51b4982379bb10b21bd86fe6d


### CtrlrX v8.0.89 11/25/2026

- *FIX*: Three files, 50 added lines:

- Source/Core/CtrlrIDs.h — two property IDs.
- Source/UIComponents/CtrlrPanel/CtrlrPanelEditor.cpp — defaults and jmin(zoomW, zoomH).
- Source/Core/StandaloneWrapper/CtrlrStandaloneWindow.cpp — Scaled canvas fit, display clamp, and lowering of the Scaled minimum-size constraint to the
fitted size.
- No component geometry, artwork, control order, MIDI routing or VST/AU editor geometry is changed.
- FIX: Thanks to @francosiuk pr 15
- https://github.com/dnaldoog/CtrlrX/commit/8b7cc76e55b7825e7adb3ecf53ea1129c29479ab

### CtrlrX v8.0.88 11/24/2026

- *FIX*:The patch restores the original design:

- maximum 4 columns;
- popup always bounded to the panel editor;
- large lists forced to four columns;
- short lists remain one column;
- values above 4 are capped;
- no panel XML or panel-builder changes.
- *FIX*: Thanks to @francosiuk pr 14
- https://github.com/dnaldoog/CtrlrX/commit/6eb84381185dd729e6ba63bd02456a25ddbf3c15

### CtrlrX v8.0.87 11/23/2026

- *ADDON*: add asynchronous colourPicker popup helper to CtrlrLuaUtils

- Add CtrlrLuaUtils::colourPicker and showColourPickerPopupCb using CallOutBox::launchAsynchronously
- Bind colourPicker, colorPicker, colourSelector, and colorSelector in Luabind
- Register the new colour picker helpers in CtrlrLuaApiLookup
- https://github.com/dnaldoog/CtrlrX/commit/57f3eae2f80eae6a3335933724633110a5bccfb5

### CtrlrX v8.0.86 11/21/2026
- *ADDON*: Colour Selector for lua [see example panel](https://github.com/dnaldoog/CtrlrDemoPanels/blob/main/Panels/DEMO/DEMO%20-%20Colour%20Selector.panel)
- https://github.com/dnaldoog/CtrlrX/commit/d3d0590c45805953ba01bbd4f9f560a821b81c3c



### CtrlrX v8.0.85 11/20/2026

- *FIX*: fuzzy search popup regression on second focus in CtrlrCombo

- Restores the click-interception and native popup guards in
 CtrlrCombo::openFuzzySearchPopup() and CtrlrCombo::closeFuzzySearchPopupIfOpen() so that re-focusing or clicking a fuzzy-search-enabled combo box a second time opens the FuzzySearchPanel CallOutBox rather than falling back to JUCE's native ComboBox popup.
- Add [null guard](https://github.com/dnaldoog/CtrlrX/commit/7517e4b488e408a32ddca75821de03596aa6aaa1) to canPerformFuzzySearch. Thanks to FrancoisUK
- https://github.com/dnaldoog/CtrlrX/commit/03edbd1f2915e8e5f74f80edd89067f0c44066c5

### CtrlrX v8.0.84 11/20/2026


- *ADDON*: Add multiple column layout for uiCombo (PopupMenu)
- https://github.com/dnaldoog/CtrlrX/commit/b7fc9f7c0043121d72bb0f034bd67f0e6d00ecb1
- *FIX*: Thanks to @francosiuk pr 12
  - uiComboSearch bypassed the native popup entirely, so
  - uiComboMenuMaxColumns and uiComboMenuBoundToPanel were ignored for search-enabled combos.
  - There was no width cap. .withMinimumWidth() is a floor, not a maximum, so long labels could extend the popup beyond the panel. 

### CtrlrX v8.0.83 11/19/2026


- *ADDON*: Right click on tab in lua Editor to reveal file in tree
- *ADDON*: Drag and Drop to reorder open tabs in lua editor
- *FIX*: In lua preferences, line background colour on APPLY was not refreshing
- https://github.com/dnaldoog/CtrlrX/commit/b7fc9f7c0043121d72bb0f034bd67f0e6d00ecb1

### CtrlrX v8.0.82 11/15/2026

Shared header (e.g. CtrlrMidiMessage.h or a small CtrlrMidiLimits.h)
MidiBuffer stores each event as [int32 time][uint16 size][data] and advances by a uint16
total (data + 6), so the largest event that survives is 65535 - 6 = 65529 bytes.
*FIX*: Declared `static constexpr int kMaxMidiBufferEventBytes = 65529;`

### CtrlrX v8.0.81 11/16/2026

- *FIX*: SysEx messages larger than 65,535 bytes can now be sent and received. Previously JUCE’s MidiBuffer corrupted them, which caused a crash in 5.6.36 (current release) and silent failures in this JUCE 8 version builds. Note: sending messages this large blocks until the data has been written (about 21 seconds for 67 KB on DIN hardware), and very large messages can’t be forwarded to a plugin host. Virtual loopback ports such as loopMIDI may have their own SysEx size limit.
- *FIX*: Momentary click behaviour on uiImageButton reverting to false on click and not latching [RE:](https://github.com/damiensellier/CtrlrX/issues/239#issuecomment-6877634671)
- *FIX*: Disappearing text in CtrlrPanelEditor Sysex field with darker L&F themes
- d0155224b Fix MIDI routing and host sample-position handling for 5.6.37 Thanks to @francosiuk pr 11
- https://github.com/dnaldoog/CtrlrX/commit/70c1823f39f25a54612bbee85483f6306e0cdb8f
- *FIX*: Fix AlertWindow not dismissing after runModalLoop() on JUCE 8

In Ctrlr 5.3.201, LAlertWindow::runModalLoop() invoked the Lua handler
registered via setModalHandler() when the window closed. The JUCE 8
port dropped that call, so scripts relying on the handler (typically to
hide the window) left the AlertWindow on screen after OK/Cancel.

- Add LAlertWindow::invokeLuaHandler() and call it from both
  runModalLoop() and runModalLoopAsync()
- Hide the window in C++ before calling the handler, so scripts no
  longer need an explicit setVisible(false)
- Log handler errors instead of swallowing them

Restores 5.3.201 behaviour for panels using setModalHandler() with
runModalLoop()
- https://github.com/dnaldoog/CtrlrX/commit/1e73cdabc6de883f86b4328da590bfa45c014284

### CtrlrX v8.0.80 11/12/2026
Merge branch 'pr-7' into dev8 thanks to francoisuk
the MIDI routing/sample-position fix is prepared on a clean MIDI-only branch behind this PR.

- *FIX*: https://github.com/dnaldoog/CtrlrX/commit/845c72e525e6661c9e5486dfde95f24b7d8522a4Combined VST+MIDI branch: 44/44
Clean MIDI-only branch: 42/44; the only failures are the two VST parameter tests this PR fixes
No VST hunks are included in the MIDI branch  Thanks to @francosiuk pr 9
- https://github.com/dnaldoog/CtrlrX/commit/845c72e525e6661c9e5486dfde95f24b7d8522a4 

.

### CtrlrX v8.0.79 11/09/2026

- *FIX*:  replaced missing property == Ids::uiTabsCurrentTab) in ValueTreePropertyChanged
in Source/UIComponents/CtrlrComponents/Groups/CtrlrTabsComponent.cpp
Thanks to Tonfisch: re
- https://github.com/damiensellier/CtrlrX/issues/239#issuecomment-6723210310
- - https://github.com/dnaldoog/CtrlrX/commit/946b2620db6e5942d17dc8b63ce0b151cc2fba36





### CtrlrX v8.79 11/07/2026

Linux: fix VST3/VST2 export from a plugin host opening several save dialogs

Exporting a VST3 from inside Reaper opened multiple file choosers, wrote the
bundle several times, and ended with a "Failed to create VST3 structure"
error. Cause: leftover duplicate FC::saveFileAsync calls in
CtrlrLinux::exportWithDefaultPanel's plugin branch, so one export started
several choosers and the empty results reached the pipeline.

- Keep exactly one FC::saveFileAsync call per branch (plugin, standalone
  classic) in CtrlrLinux::exportWithDefaultPanel.
- Cancelling the chooser now reports "User cancelled the export operation.",
  the exact text CtrlrPanel treats as a quiet cancel. Previously the plugin
  branch used different wording, so a cancel showed the "Failed to export
  panel" popup.
- Remove temporary debug output from the export path.
- VST3 export: fail with a clear message if no destination was chosen or the
  bundle folder can't be created, instead of building "/Contents/x86_64-linux".
- https://github.com/dnaldoog/CtrlrX/commit/b454caddec6b65c6479e8b7be6e23f5b1f056c52

### CtrlrX v8.78 11/06/2026

##### Performance (large panels)
- JUCE XmlDocument::readQuotedString() was O(n^2) in attribute length: a value built
  from many chunks called String::appendCharPointer() (which strlen()s the accumulator
  and reallocates to the exact size) for each one. It now accumulates bytes in a
  MemoryOutputStream and converts once. XML parse on a 29 MB panel: 30.7 s -> 0.19 s.
  Applied by patches/juce_xml_parser_perf.patch at configure time.
- CtrlrPanelResourceManager::importResource(): when the destination file already exists at
  the expected size, skip the base64 decode and the disk write entirely. 228 file rewrites
  per launch -> 0.
- CtrlrPanelResource::computeContentHash(): hash the file with File::hashCode64() instead
  of reading it and building a 1.33x base64 copy.
- CtrlrPanelResourceManager::guessType(): identify images from an 8-byte header instead of
  decoding them with ImageCache::getFromFile(). 228 PNG decodes per load -> 0.
- Thanks to @francoisuk and @sgorpi
- Added run_tests.bat automation for Tests
- https://github.com/dnaldoog/CtrlrX/commit/1c62852b6388a9210def43811d74d851e47c02fa

##### Fixed
- Tabs: uiTabsCurrentTab is accepted as an input again (panels switching tabs with
  setPropertyInt() silently did nothing), and the uiTabsCurrentTabChanged Lua callback is
  actually invoked (it was resolved and never called). The KronosKontrol EDITOR button
  relied on both.
- Lua timers: an exception raised inside a timer callback was swallowed (the timer was
  disabled with no report). It is now logged at LuaRuntimeError level. The modal
  AlertWindow used before 5.6.37 is not restored: a message box from a timer path can fire
  while another modal is up and hangs headless runs.

##### Tooling
- CtrlrPanelProbe (CtrlrX PR #337) integrated under Tests/. Opt-in, because the root
  CMakeLists adds Tests/ whenever it exists and Tests/ fetches GoogleTest:
      cmake ... -DCTRLRX_BUILD_TESTS=ON
      cmake --build ... --target CtrlrPanelProbe
  Release builds are unaffected by default.

##### Known differences from upstream
- resourceHash values written by this build differ from upstream (computeContentHash above),
  so a panel saved by an older build may be re-imported once.
- The resource cache check compares file size only.


### CtrlrX v8.77 11/05/2026
- Removed Custom Multi Message function (throws asserts)
- Restored Copy/Paste in CtrlrMultiMidiPropertyComponent
- Fix: remove multimessage line (clear_svg) not working
- https://github.com/dnaldoog/CtrlrX/commit/51cd978a85facf0ebbc718c2d3ce09e4d150e200


### CtrlrX v8.76 11/05/2026
 CtrlrX v8.76 11/05/2026

Fix undefined return from CtrlrValueMap::getMappedValue().

getMappedValue() indexed values[] with no bounds check. For a
modulator with no value map (empty array), or an index past the end
of the map, juce::Array::operator[] returns a default-constructed
element whose numericValue is never initialised. Callers such as
CtrlrModulator::getValueMapped() therefore got whatever was in
memory: a different garbage number on each run (e.g. 15532, 10572,
22048 on 5.6.35/5.6.36), or an incidental 0 depending on allocation
patterns.

Behaviour now:
- Empty map: return valueIndex (identity), so a modulator with no
  value map reports its own value (64 stays 64).
- Index out of range: clamp to the first/last entry, so the last
  mapped value repeats past the end of the map.
- In-range indices are unchanged.

Verified with a 7-entry map (last entry 99): indices 0-6 are
identical before and after, and indices 7-10 now return 99 where
5.6.36 returned 22048 and the previous release returned 0.

Behaviour change: callers that relied on getValueMapped() returning
0 for a modulator without a map, or for an out-of-range index, will
now see the modulator value or the last mapped value respectively.
- https://github.com/dnaldoog/CtrlrX/commit/d727003622b7c8d56c73e5605a4957bdf58d700c
  
### CtrlrX v8.75 11/05/2026
##### Fixed
- Exported panels now pick up updated resources (images etc.) when a
  user upgrades to a new version of the panel. Previously, old
  resources stayed in use until the settings folder was deleted by hand.
- Fixed a crash on relaunch for exported panels that include a licence.

##### Notes
- Each user's first launch after upgrading re-imports the panel's
  resources once. After that, resources are only re-imported when the
  exported panel changes.
- Deleting .delete_me_to_reload_resources still forces a manual reload.
- https://github.com/dnaldoog/CtrlrX/commit/c5a78be6f3064e798ef861e7885851b55b0cbc02

### CtrlrX v8.74 11/04/2026

- Added tighter search results to fuzzy search in modulator list 
- Added toggle for JSON save patch/Load patch in restricted menu 
- Changed CtrlPanelFindProperty autocomplete and clear button
- https://github.com/dnaldoog/CtrlrX/commit/cacab2133a501049b73c10ba1bbaae41508d8a83


### CtrlrX v8.73 10/31/2026

- Refactor CtrlrWindows.cpp
- Reintroduce licence prompt for ASYNC dialog
- Export: ask whether to attach a licence (async, JUCE-drawn dialog) before
  exporting; the text is passed to CtrlrPanel::exportPanel via a new
  licenseText parameter. Covers .bpanelz, restricted/standalone instance
  export on Windows, Linux and macOS.
- Load: exported standalones show the embedded licence before the panel is
  created (CtrlrManager::addInstancePanel). Accepting loads the panel,
  declining quits. The "resources imported" marker is now written only after
  a successful, accepted load, so declining prompts again next launch.
- CtrlrPanelResourceManager::restoreState no longer shows a blocking dialog;
  licence handling moved to confirmEmbeddedLicenseAsync.
- CtrlrEditor::applyActivePanelSettings applies panel-dependent editor
  settings when the panel is created after the editor.
- Linux: getVST3PluginPath() resolves the running binary via /proc/self/exe
  (previously a cwd-relative path that could be wrong, making the standalone
  export copy fail).
- Export overwrite prompt (Windows): only shown when the extension correction
  retargets the path, so there is no longer a duplicate prompt. macOS: the
  confirmed-overwrite branch now continues the export instead of stopping.
- macOS: removed an unused FileChooser; fixed log lines that added an enum
  or bool to a string literal (undefined behaviour).
- Panel pointers held across dialogs are now juce::WeakReference.
- Fix SVG icon not showing for large panels
- Lua editor: show folder path in tab tooltip (e.g. /COMPONENT/TVF)
- [https://github.com/dnaldoog/CtrlrX/commit/4c5dc6bbb2c972176afeef320442aa170afc9252](https://github.com/dnaldoog/CtrlrX/commit/5de6368728ab87c2e3f231071db0e314c68aa5ee)

### CtrlrX v8.72 10/25/2026

- Fixed: panel:isLoading() no longer uses a fixed 400 ms cooldown. It now
  stays true until all work queued during panel load has finished, so
  Lua callbacks guarded by it are reliably skipped during load and run
  immediately afterwards (no timing dead zone, including on large
  panels and in Standalone).
- Update to CtrlrModulatorProcessor::setParameterNotifyingHost()
    Re: https://github.com/damiensellier/CtrlrX/pull/324
- https://github.com/dnaldoog/CtrlrX/commit/decc196f00925b755b91466aa4d56226307c6420


### CtrlrX v8.71 10/24/2026

- Fix PopupMenu::showAt() leaving menu window open in JUCE 8
- The sync show helpers pump the message loop around showMenuAsync() to
stay compatible with legacy Lua panels. 
- In JUCE 8 the menu callback
fires before the popup window is fully torn down, so returning
immediately sometimes left the main menu on screen until the next
click (roughly every other selection).
- After the callback fires, dismissAllActiveMenus() and pump the
  dispatch loop until no modal components remain (250 ms cap)
- Track the target component with a SafePointer and abort the wait if
  it is deleted while the menu is open
- Use shared state for the result so a late callback cannot write to a
  dead stack frame
- Pass the target component through showMenuSyncAtComponent()
- Added Static/Instance identifiers to LuaApi what() browser
- Lua editor: trigger autocomplete by context (=, :, .) rather than every keystroke
- Removed LuaAPI.xml as all classes are for AutoComplete and API Inspector 
looked up through CtrlrLuaApiLookup() c++ classMap
- Refactored `isLoading()`: [See here](https://github.com/damiensellier/CtrlrX/pull/336#issue-6011724625)
- https://github.com/dnaldoog/CtrlrX/commit/44f15470ce4e139521fa243a69529fa560e885bc


### CtrlrX v8.70 10/21/2026

- Fix Assertion failures with juce::TooltipWindow tooltip;
- Changed to juce::SharedResourcePointer<juce::TooltipWindow> tooltip;
- Restrict open panel to bpanel(z) etc
- Added table formatting to CtrlrMarkdownParser
- Added luadebugger help section
- Added ctrlrLuaExternalEditorEnabled to auto isPropertyOrphan = [](const Identifier &key) -> bool {
- Increased debugEditor window height and orange background colour
- https://github.com/dnaldoog/CtrlrX/commit/38be360bb8c556a2fe5ca8c1e3e66d61339572a7

### CtrlrX v.8.69 10/19/2026

- Lua external editor: keep tree and scripts folder in sync, make saved panels self-contained
- Workspace scan now handles subfolders: files in a subfolder are imported into a
  matching method group, stale entries are pruned, and the result dialog shows
  what was imported, tracked, removed and skipped (with reasons)
- New tree-to-disk sync: moving methods between groups, or renaming groups or
  methods, in the Lua editor now moves the .lua files on disk to match
- Enabling external editing uses a new exporter: a method keeps its name (no more
  name2.lua), an existing file with different content is saved as name.lua.bak,
  and methods that can't be exported cleanly stay in the panel and are reported
- Disabling external editing moves the code back into the panel
- Save, Save As and compressed/binary export now write a self-contained copy of
  the panel (code inline, external editing off), so panels opened on another
  machine or after clearing settings no longer show 0-byte functions
- Built-In methods are never exported to the scripts folder (fixes what2.lua,
  what3.lua... piling up on every panel open)
- [https://github.com/dnaldoog/CtrlrX/commit/92a6b16a21342ae54802618a40ade1629a027726](https://github.com/dnaldoog/CtrlrX/commit/4b44fe8efc8e9f0ebc21dadecc73e27fbde7e892)
  
### CtrlrX v.8.68 10/19/2026


- Fixed error with __Built-In__ files duplicating when External Editor enabled.
- Stop lua editor creating duplicate function names.
- Added new stop icon in lua debugger.
- Added icon switching to lua editor when external editor engaged.
- Added "Scan workspace ..." in *Panel* menu for better visibility.
- Renamed `postrm-deb` to `postrm` - apt only supports postrm.
- `sudo apt remove ctrlrx` now removes `~/.vst3` folder.
- Decision made to retain vst3 files in /usr/share - it is not usually a DAW folder location so duplicate with ~/.vst3 unlikely;
  - (note retained to satisfy apt/dnf remove
- https://github.com/dnaldoog/CtrlrX/commit/86c02db3ae8c83b00b8ca1696cd331cbc3ef3135

### CtrlrX v.8.67 10/17/2026

- Restored clidebugger interface to editor.
- updated luadebugger.lua for JUCE 8 compatibility.
- External two-way synced editing in VS Code, xcode etc now possible.
- Restored *Built-In* code folder in lua editor (read only).
- Added guard to only import legal lua filenames into lua editor.
- Added guard to prevent illegal function name creation in callback/mouse events Property editor.
- Fix assertion in CtrlrChildWindow by using getDesktopWindowStyleFlags().
- https://github.com/dnaldoog/CtrlrX/commit/1d969b5d0359be0cecd91841b0a778e1661be67c

### CtrlrX v.8.66 10/13/2026

- Add searchable column picker to Modulator List (floating window on Linux).
- Table-drive Modulator List default columns and highlight them in the picker.
- Add Defaults/OK/Apply button layout to Lua editor settings, guard reset dialog.
- Fix assertion in CtrlrChildWindow by using getDesktopWindowStyleFlags().
- Restored clidebugger files to prevent crash when removing from lua editor.
- https://github.com/dnaldoog/CtrlrX/commit/8df187ad974615b5815ac77935eedbc52870938a

### CtrlrX v.8.65 10/10/2026

- Toggle between classic Add to Modulator List PopupMenu and new CallOutBox.
- Fix Wayland/X11 closing window when default sort button clicked.
- Lua Preferences Editor changed behaviour of RESET/APPLY button (does not close window).
- Lua Preferences added OKAY button.
- Fixed infinite ASYNC loop with reset button in Wayland/X11.
- Lua Preferences combo Syntax Highlighting was not persisting across sessions.
- Version 8.65.1 updates incorrect versioning. (10/11/2026).
- [https://github.com/dnaldoog/CtrlrX/commit/96c944938422c8b38354f372bfba04470803bfdb](https://github.com/dnaldoog/CtrlrX/commit/96c944938422c8b38354f372bfba04470803bfdb)

### CtrlrX v8.64 10/08/2026

- Changed Modulator List Add/Remove menu (with fuzzy search).
- Flag Matrix tab Static/Send Snapshot acts as radio button toggle.
- [https://github.com/dnaldoog/CtrlrX/commit/4c8e78bb17e3e0ae70d17f09dc1ad61809d39561](https://github.com/dnaldoog/CtrlrX/commit/b0b4a4d5086935e326b642f515162cc0bdf181f6)

### CtrlrX v8.63 10/05/2026

- Added label component save object to JSON file.
- Repositioned Save patch to File menu.
- Removed Edit menu in restricted instances.
- Removed *Save CTRLR State* menu item placeholder.
- https://github.com/dnaldoog/CtrlrX/commit/4c8e78bb17e3e0ae70d17f09dc1ad61809d39561

### CtrlrX v8.62 10/04/2026

- Added AboutWindow and Send Snapshot to Internal Functions callback.
- Added [Flag Matrix TAB](https://github.com/dnaldoog/CtrlrX/commit/9c11bea382a0bd152945dd68516e5035e7d9070f) for "is Static" "Save To File" and "Exclude Snapshot"
with fuzzy search
- Reimplemented Snapshot save/load from/to file.
- Safe JSON Parsing: Robust DynamicObject property extraction.
- Smart Filtering: Defaulting to save parameters while bypassing static UI elements.
- MIDI Bus Protection: Pausing panelMidiPauseOut during parameter application to prevent hardware choking.
- Confirmation Dialogs: Preventing accidental patch overwrites.
- Add panel UID as check for loading JSON file.
- Added clipboard of UID so user can edit JSON file directly if dev changed UID.
 and the JSON recorded the old UID.
- AlertWindow dialog for end user to set Global MIDI delay and snapshot MIDI delay.
- Fix Modulator list [ViewTree crash](https://github.com/dnaldoog/CtrlrX/commit/cd770ef997390e02a5b701be7062e8080a108a59)
- Fix [Fuzzy search](https://github.com/dnaldoog/CtrlrX/commit/385a67185b5ef0454b1f52e45e69b568d3035423) for Modulator list ViewTree
- https://github.com/dnaldoog/CtrlrX/commit/4bae97756434339d20cc91f3cebbe9adaca0c809

### CtrlrX v8.61 10/02/2026
- Fixed duplicate	panels appearing in exported instance (restricted was okay)
- Restored previously removed what() and how() functions critical	to the gui version in lua editor
- Added weak reference guard to exporting panel in Async	environment
- https://github.com/dnaldoog/CtrlrX/commit/740f3525c82738c917be052ffafc44619c17337f


### CtrlrX v8.60 09/29/2026

- Refactor CtrlrEditor.cpp/h
- Contrasting font to BG property editor
- Added resize grips
- fix screen zoom in scaled panel mode in editor.
- fixed RPM error expecting libcurl to be compiled using GnuTLS
- https://github.com/dnaldoog/CtrlrX/commit/7da8f958ddceec7ab26ed639845ac2b2a475284e

### CtrlrX v8.59 08/28/2026
- Rewrite of exported Viewport logic
- - Added three options
 1. **Scrollable** (Panel sits within designated Viewport with scrollbars)
 2. **Fixed** (panel cannot be resized)
 3. **Scaled** (panel stretches with mouse drag)
- Added remove property menu option
- Added help for Viewport options
- https://github.com/dnaldoog/CtrlrX/commit/69ad2ea5dd3954f246d055e636a1b45f07d43ae1
### CtrlrX v8.58 09/25/2026
- reduced preferences window size for smaller screens
- added guard against null `CtrlrLuaMethodProperty::refresh() if (owner == nullptr) {}`
- https://github.com/dnaldoog/CtrlrX/commit/3ceffc7d223cbbae368526e4bdee13a3b092d057
### CtrlrX v8.57 09/24/2026
- Removed tables from `methodList `combo
- Alphabetically sorted by User,(Mouse) Event,Callback,System
- Version 8.57 updates some code that somehow wasn't committed for version 8.56
- https://github.com/dnaldoog/CtrlrX/commit/c4ff271f811116b62b12c41db33a1fe1fc55743e
### CtrlrX v8.55 09/23/2016
- updated nondescriptive label names in CtrlrLuaMethodCodeEditorSettings.cpp
- Fixed long standing issue with uiImageButton unresponsive to mouse events
- https://github.com/dnaldoog/CtrlrX/commit/27b87b250e435c7513cdcfd5e7f422b3e9f213e9

### CtrlrX v8.54 09/22/2016

- Fixed new overload Luabind missing definition getResourceAsImage() for SVG parsing.
- https://github.com/dnaldoog/CtrlrX/commit/67d11ac83252eaf3cc1fd33fffc5dcde41d7d6bd
- Included rcedit in iss installer / changed YML to shell: pwsh for Windows Installer
- - (_Custom icons were not working in remote CI but working locally_)
- - **macOS**: Exported panel instances (standalone, AU, VST3, AAX) could
 fail to launch on Apple Silicon with no error message, due to an
 invalidated code signature after export. Exports are now re-signed
 automatically (ad-hoc by default, or with a configured certificate).
 Verify with `codesign -dv --verbose=4 <path>`.
### CtrlrX v8.53 09/21/2026

- Linux can now export restricted instance with custom SVG icon
- Linux export option automatically to `/home/$USER/.local/bin`
- - Custom icon and app will show in Linux app menu
- Fuzzy search for Modulator List
- https://github.com/dnaldoog/CtrlrX/commit/0c8d99260364488cadcb359ec55f1320507416d4
### CtrlrX v8.52 09/19/2026
- Removed all obsolete debugger code
- MacOS - can now export app with custom icon
- Added Simple LuaAPI class browser to lua Editor 
  - Based on data returned by what(o) and how(), not from LuaAPI.xml - coming directly from luabind's internal dynamic reflection system.
- https://github.com/dnaldoog/CtrlrX/commit/6b7eea778c8e3fe07d423c8cc83bc787bdc6905f
### CtrlrX v8.51 09/19/2026
- Add SVG as background; scales to current window size
- Windows only - export executable with custom icon
- Refactored [dialog windows](https://github.com/damiensellier/CtrlrX/issues/327#issuecomment-5723388623) 
- https://github.com/dnaldoog/CtrlrX/commit/787c352e1b040c7408245be2b2183f189b347cb4
- https://github.com/dnaldoog/CtrlrX/commit/e88f4308040fb3d478b3ffebc774fd92c83b0c50
- https://github.com/dnaldoog/CtrlrX/commit/3ef9c59773f0735b4c86614223fc8a0e0e4b2b51
- https://github.com/dnaldoog/CtrlrX/commit/5f8ed2fddf9c249f88f9adb4a5d1d0e7615b59e3

### CtrlrX v8.50 
- Fix segfault crash in Linux DAW Ardour [Re:](https://github.com/damiensellier/CtrlrX/issues/328)
- Add PluginHostType/SystemStats to [Luabind](https://github.com/damiensellier/CtrlrX/commit/6f0125670935d511ce37b6ecb808f0f2f87fa02c)
- Updated LuaAPI.xml to include various new Async functions
- https://github.com/dnaldoog/CtrlrX/commit/d39a776599cbd5c2c611bbc46df948888534b1a3

September 17 2026

### CtrlrX v8.49 
- Fix crash on second launch: restoreState() destroyed the active panel before restoring into it
- Fix missing Native dialog overwrite prompt - refactor namespace FC
- https://github.com/dnaldoog/CtrlrX/commit/9277436c5095b5dee4204e844a7eacd31cf532b3


September 16 2026
### CtrlrX v8.48 
- Added `panel:isWaylandSession()` detection script
- Added Warning window for dev using panel drag and drop handlers
- Refactored Wayland detection code
- https://github.com/dnaldoog/CtrlrX/commit/706330b86d05c17a6434d074325f8c84b9f69e96

September 10 2026

### CtrlrX v8.47 
- Update CtrlrMac.cpp codesigning
- https://github.com/damiensellier/CtrlrX/commit/a41c63d25ea1b9a8217e2740bea22868c4da1246

September 10 2026
### CtrlrX v8.46 
- Removed white square surround from Gnome tray logo `CMakeLists.txt`
- Added Help menu item feature for Ctrlr Expressions
- Fixed missing tray icon in Debian
- Debian / vst3 name plugin not detected `cat "$HOME/.vst3/CtrlrX.vst3/Contents/Resources/moduleinfo.json"` changed / CtrlrLinux.cpp trim function on plugin name
- Reverted CtrlrMac.cpp 
- https://github.com/dnaldoog/CtrlrX/commit/21101af42c5a9ec3c7026a443a71efc806cf86a8

September 09 2026
### CtrlrX v8.45 
- rpm/deb install to non existent ~/.vst3 folder was setting root permissions
- Linux settings and Resources are now stored in `~/.config/CtrlrX` - _not_ `~/CtrlrX `(_note that current folder `~/CtrlrX` will be moved on load_)
- https://github.com/dnaldoog/CtrlrX/commit/4231b36030352d0997918a616bba742e0e622168

September 08 2026

### CtrlrX v8.44 
- Changed LuaJIT toggle text `Enable Compiler/Disable Compiler `
- Restored Windows Installer
- https://github.com/dnaldoog/CtrlrX/commit/190693989aa805bd80d1b4c4292cfb5798f8a519

September 08 2026

### CtrlrX v8.43 

- Added desktop icons for Linux
- DEB RPM installers
- tar.gz generic file still available
- Added support for preventing crash in MacOS codesigning LuaJIT jit code (_untested_)
- CMakeLists.txt switch for LuaJIT off MacOS
- Added LuaJIT guards for MacOS 
- https://github.com/dnaldoog/CtrlrX/commit/52c0b9f70c797c53c065e4536a0ac5b7cf65c0d7
- https://github.com/damiensellier/CtrlrX/commit/f2bf15a166d818f124b5a69adaaf3bd167283758

September 7 2026

### CtrlrX v8.42 

- //Commented out Disable LuaJIT compiler on macOS to prevent W^X memory protection crashes with #if 0
- https://github.com/dnaldoog/CtrlrX/commit/e8ee92cc0e3eec8670f1bffe7c67df0a1d57e1a1

September 4 2026
### CtrlrX v8.41 
- Disable LuaJIT on macOS under JUCE_MAC to [avoid security crashes](https://github.com/dnaldoog/CtrlrX/blob/20ed462fa340b2e5bff1eb984704beba598479f9/Source/Misc/luabind/examples/cpp_lua_roundtrip.cpp#L62)
- Added pure virtual function declaration back in `void customLookAndFeelChanged(LookAndFeelBase *customLookAndFeel = nullptr) {}`
- Changed logo to red theme to help determine which version is running in tray (will eventually revert back to black and white logo)
- Added radio button option for CtrlrToggleButton using LNF themes
- https://github.com/dnaldoog/CtrlrX/commit/c1d88935f7fbd2b75d09dfa91a368a3ff5f68165

September 3 2026
### CtrlrX v8.40 
- Restored JUCE_PLUGIN_NAME to CmakeLists.txt to ensure correct panel name in DAW
- https://github.com/dnaldoog/CtrlrX/commit/fba1ce721a50a9d6ddb85532018a1c2dd7aec4fa

August 29 2026
### CtrlrX v8.39 
- replacement UTF-16 MemoryBlock needed padding to match the exact byte size of the search block CtrlrWindows.cpp
- https://github.com/dnaldoog/CtrlrX/commit/b3ab55bdff682cd20ad68b791ea04c712409d00a

August 27 2026
### CtrlrX v8.38 
- update CtrlrWindows.cpp to #if JUCE_WINDOWS, not JUCE 8
- https://github.com/dnaldoog/CtrlrX/commit/0bd609d897ea5bb1d18ce4d6af2869063e157b65
### CtrlrX v8.37 
- Plain ASCII search blocks fail to match UTF-16 strings because of interleaved null bytes (`0x00`) in Windows VST.3 panel name
- Windows vst3 exports were named CtrlrX.vst3
- https://github.com/dnaldoog/CtrlrX/commit/433980b70fc48043c678734b59ac582e21cc6e19

August 27 2026
### CtrlrX v8.36 
- Fixed CtrlrPanel.cpp bug with guard `if (outputDevicePtr != nullptr) {   outputDevicePtr->closeDevice(); }` *line 649*
- https://github.com/dnaldoog/CtrlrX/commit/6f14285761284ac2f1e3403be9dfc5e853edf2c5

August 27 2026
### CtrlrX v8.35 
- lua can now write utf-8 characters to panel
- https://github.com/dnaldoog/CtrlrX/commit/ef3c811ddb1d9abc6a17c084c3407820ec571728

August 27 2026
### CtrlrX v8.34 
- MIDI devices were not refreshing on reload in Linux. Added 1.25ms delay before scanning MIDI devices on load.
- https://github.com/dnaldoog/CtrlrX/commit/3c2e014e25da45a09d2ce95f37b95c5b8661af42

August 26 2026
### CtrlrX v8.33 

August 25 2026
- Added text editor for uiButtton https://github.com/RomanKubiak/ctrlr/commit/a77a961fbfaa7362e6eba38e2d2cc05112cc79ba

### CtrlrX v8.32 

- Fixes unresponsive IncDec colour change for CtrlrSlider/CtrlrFixedSlider LNF- custom colours
- Fixed missing background image in CtrlrGroup

- https://github.com/dnaldoog/CtrlrX/commit/ed93a1e35f3ccfc0fd22d49326d64b01fefe18cb

August 25 2026

### CtrlrX v8.31 



- Added luabind support for 8/9 argument drawFittedText in LGraphics.cpp
- Fixed uiGroup not updating old panels' settings.
- https://github.com/dnaldoog/CtrlrX/commit/42f952f920d9fed98e0d372cde7e34eb31454f41

August 24 2026

### CtrlrX v8.30 




- askTextForInputWindow Async/Sync
- utils.openMultipleFilesWindow (never working before in previous versions of Ctrlr(X))
- utils.openFileWindow()
- Fixed Ctrlr+/ not commenting all lines on multiple line selection (See v8.29 - side effect)
- https://github.com/dnaldoog/CtrlrX/commit/28b504a7a511a4625fa40b8d4b001172bf204613

August 23 2026

### CtrlrX v8.29 



- Fixed lua comment code Ctrlr+/ commenting out line below
- CtrlrGroup now uses Ids::uiGroupLookAndFeelIsCustom to record custom settings and recall after setting LNF 
- https://github.com/dnaldoog/CtrlrX/commit/2b5d32c5caf4b4decfc33e7483bda3639ecbbfad

August 23 2026


### CtrlrX v8.28 

August 22 2026

- CtrlrToggleButton now uses Ids::uiButtonLookAndFeelIsCustom to record custom settings and recall after setting LNF 
- Added support for LNF/User colour retention in uiCombo 
- Added missing Play button in Debug Window
- https://github.com/dnaldoog/CtrlrX/commit/d7c60591aee6cd337bfb75f91c1ecb0fda4c4a1f
### CtrlrX v8.27 

August 21 2026

* Add recall user colours for
  * uiButton
   * uiFixedSlider
   * uiSlider
- Restored missing fonts to lua debugger


### CtrlrX v8.26 

August 21 2026

- Added Async questionWindow function and backwards compatibility for older Sync version
- In progress fix for buggy LNF toggling between LNF and custom colours
- Fixed blank property filed for panel properties
- https://github.com/dnaldoog/CtrlrX/commit/c0202e861dafaef6228feb3f35cccd0f7dbe9ee1
### CtrlrX v8.25 

August 17 2026

Combo always aligning left even when set to centre on load
- https://github.com/dnaldoog/CtrlrX/commit/85dac7e3ea9e93ae46fcc2d746b085dbefd0f413
### CtrlrX v8.24 
August 17 2026
- uiCombo setProperty was set to String "centred" which produced 0 not 36
- https://github.com/dnaldoog/CtrlrX/commit/5afdcd0447c4029b0a858e1e2bff79f8151b2a7e
### CtrlrX v8.23 
- Fixed right click menu squashing down to panel size. On very small panels was unusable
- Changed highlight colour in CtrlrpanelEditor darkMagenta/White
- Added 'red' Ctrlr logo to about page (Temporary for development)
- https://github.com/dnaldoog/CtrlrX/commit/5a5dae6fd9cda6ddd678c3cd710816ecdaee2842
### CtrlrX v8.22 
- Fixed `m:showAt(comp,h)` freezing Ctrlr on close by making the menu non-blocking: the click completes normally,
and the menu's action now runs once the user actually makes a
selection, instead of the app freezing to wait for it.
- https://github.com/dnaldoog/CtrlrX/commit/0f878fb039e0e6d55048b705022945255e8627ca
### CtrlrX v8.21 
- Add Luabind support for ret=PopupMenu:showAt(comp,height);
- Fix for Fuzzy Search / popup menus appearing as overlay on second mouse enter
- About window shows build version, not JUCE version
- https://github.com/dnaldoog/CtrlrX/commit/52203c3872b55f4c1470b7a93e126093302e7111
### CtrlrX v8.20 
- Add backspace to fuzzy search.
- https://github.com/dnaldoog/CtrlrX/commit/b4e14a0be2dc4de1640f08c3baccb4e61e4b2ed2
### CtrlrX v8.19 
- Added right click create table/class in CtrlrLuaEditor
- https://github.com/dnaldoog/CtrlrX/commit/b5e6c447dfd773cda5af1732d5b91f36dd40254f
### CtrlrX v8.18 
- restored valueTreePropertyChanged from 5.6.36 - uiSlider value colour was overriden with 'white' colour
- Added initLookAndFeelDefaults in CtrlrInlineUtilitiesGUI.h gui{} to address findColour() default asserts noise
### CtrlrX v8.17 
- Made improvements to Layer Drag Drop
- Layer Editor now has indicator line to show drag drop destination target
- Smoother drag/drop experience. Various refactors using Base Juce code
- https://github.com/dnaldoog/CtrlrX/commit/088bb3abc8a0d5a9d37250811104064f7b191cd3
### CtrlrX v8.16 
- Fix FuzzySearch toggle EditMode fix re: void CtrlrCombo::panelEditModeChanged(const bool isInEditMode)
- Fix infinite loop _crash_ with mouseMove on components JUCE 8 only
- Refactored console editor. Added clear input/output options
- https://github.com/dnaldoog/CtrlrX/commit/b67f930b0dfca67747078850d62c8cff7b16cba4
### CtrlrX v8.15 
- Fix FuzzySearch toggle EditMode disengaging (thanks Damien Sellier)
- https://github.com/damiensellier/CtrlrX/commit/1d9a6b16ebad6b43e45bc75e5ba7a9570413066f
- https://github.com/dnaldoog/CtrlrX/commit/4deb1f33d2c28c1004eb0e8d440b78eb73be9818
### CtrlrX v8.14 
- Redesign/refactor of MIDI Monitor
- Right click MIDI monitor 'Clear' option
- Added option to clear all MIDI types for display
- New colour theme
- Added MIDI Device name to MIDI in/out title (Window must be closed to refresh)
- Restored on/off AutoComplete toggle in lua editor preferences
- https://github.com/dnaldoog/CtrlrX/commit/e0ead77882ef904ba5fc53c01740b0cf14440283
### CtrlrX v8.13 
- Added on/off switch for autocomplete in lua editor preferences
- https://github.com/dnaldoog/CtrlrX/commit/7303c16b9b32b4686fd1471ce9df269e267d7623
### CtrlrX v8.12 
- Some Properties were missing in CtrlrSlider.cpp valueTreePropertyChanged()
- https://github.com/dnaldoog/CtrlrX/commit/7303c16b9b32b4686fd1471ce9df269e267d7623
### CtrlrX v8.11 
- Add theming for Combo LNF _uiComboMenuHighlightColour_
- https://github.com/dnaldoog/CtrlrX/commit/50bfd787bc6968f9bcbb4565ff3200c5d15d1ba7
### CtrlrX v8.10 
- Reverted CtrlrCombo.cpp to https://github.com/dnaldoog/CtrlrX/commit/9b54b5c9202357a789bd6140b8817855e184dfc8
### CtrlrX v8.09 
- Restored styling of uiSlider, uiFixedSlide
- Restored Ctrlr &lt;Sans-serif&gt; default fonts
- Fixed _FONT_Electronic Highway Sign_ not changing size
### CtrlrX v8.08 
- FONT_LCD was uniquely triggering the CoreText 0xffff pointer crash on Apple Silicon M2
- FONT_LCD.ttf had 'hyphen' incorrectly mapped to U+2010 // should be U+002D which was blank.
- Fixed Digi.ttf not rendering correctly
- Now you can add hyphen to text in FONT_LCD.
- Also renamed Font name and Family name to match to avoid 'missing' error when panel was saved in Windows but loaded in MacOS
- Added guards to CtrlrFontManager to prevent Font Loading crash in MacOS M2 (not tested)
- Added default findColour() to CtrlrManager constructor to avoid numerous asserts in debug mode with older panels
- https://github.com/dnaldoog/CtrlrX/commit/e2ad825427079d7446cd9b75bd7859d81408cc65
### CtrlrX v8.07 
* Restore missing Save panel code
* Restored save file notification for Save/Save versioned/Save As ...
* Fixed CtrlrPanel not updating default Constructor _Panel name_
### CtrlrX v8.06 
* Scaling fix for LNF uiCombo Arrows
* Fixed Font rendering in Combo
* https://github.com/dnaldoog/CtrlrX/commit/ca3f9367593565c1f4c11f6783d53ecfb61f83dd
### CtrlrX v8.05 
* JUCE 8 LookAndFeel_V4 modernization & CtrlrCombo LF refactor
* fixed LNF for combo
* https://github.com/dnaldoog/CtrlrX/commit/85df57a1313b8d21273cbecff3540b39a380b461
### CtrlrX v8.04 
* **Right click editor menu** positions near mouse
* https://github.com/dnaldoog/CtrlrX/commit/23b48ece290bc39be05814c4e11e430975ae6871
### CtrlrX v8.03 
* **Fixed LookAndFeel** for uiSlider. Fixed default V3 theme for uiCombo
* If custom LNF set on component and panel LNF changed, custom LNF remains.
