# CompassNavigationOverhaul - changelog

Rule 61: this mod's own history, kept beside the code it describes.

> **The entries below this line were RECONSTRUCTED from `version-ledger.json` on
> 2026-08-27, not written at the time of the change.** They carry only what the ledger
> recorded - the status and the evidence - so they are thinner than a real entry and may
> be missing changes the ledger never captured. Treat them as a starting point rather
> than a record. Everything from the next version onward is written as it happens.

Each version carries its **version-ledger status**: **working** (observed in game),
**untested** (built, not confirmed), **failed** (built but broken; the number was
reclaimed), **scratch** (a hypothesis-test build that never held a real number).

<!-- VERSIONING-RULES -->
> **Versioning rules (CLAUDE.md rules 6 and 48 - identical for mods and documents):**
> * `X.Y.Z`. A change increments the THIRD number. At `.9` the MINOR rolls: `1.0.9 -> 1.1.0`;
>   `1.0.10` never exists.
> * The next number is **LAST WORKING + 1**. A failed, scratch or untested test build does NOT
>   consume its number - the next attempt at the same step REUSES it.
> * Numbers are never typed. ONE tool, role `version-gate` (`resolve.py run version-gate`), holds every version rule
>   and is a GATE that fails: `bump` issues the next number and writes every location, `record`
>   proves it working (evidence + the binary's hash), `gate` refuses packaging or finalizing
>   anything it did not issue. Documents go through `docs-pipeline.ps1 -Action bump` and the rules
>   through `rules-version.ps1 -Action bump`, both of which take their arithmetic from that same
>   tool. A number typed by hand is wrong until the tool agrees.

## 1.2.5 - 2026-12-19 - untested

### Fixed
- The installer pre-selects the build for your game version. Both options were offered without a game-version check, so the wrong one could be pre-selected.
- A custom map marker placed while Flat World Map Framework is installed showed a distance about ten times too far, with an arrow saying it was above you. That mod raises the world map, and the game stores the marker at the raised height (180000 units up). A marker higher than any land is now measured from the ground: the land's height where it is loaded, your own height where it is not.

## 1.2.4 - 2026-11-23 - working

### Fixed
- With Show undiscovered location markers on, the name and distance under the compass could stay on a marker that was gone or sit under the wrong marker (bug 1179030). Since 1.2.3 the compass movie redraws every marker each update; the name is now pointed at the focused marker's current icon every frame.
- With Show undiscovered location markers on, the focused marker's icon could switch between its normal and enlarged size while moving, or another marker could be drawn enlarged instead (bug 1179030, from the reporter's video). The compass movie enlarged whichever new icon matched a reference to an icon it had just removed, which stops matching when markers enter or leave the list. The icon sizes are now set every frame from that frame's markers and focused marker.

## 1.2.3 - 2026-11-22 - untested

### Fixed
- With newer Map Marker Framework builds (CoMAP 4), the diagnostics no longer report the CoMAP compatibility patch as "skipped": those builds handle the compass themselves, and the report now says no patch is needed.
- A location you have seen but not yet visited now counts as undiscovered for the unknown marker, the same way the game itself draws it, so it no longer shows its real icon while its neighbours show "?".
- With "Undiscovered means unknown marker" on, undiscovered locations on the compass show the unknown-location "?" marker again, as the setting says, instead of a small arrow. Works with this mod's own compass and with UI skins whose compass movie carries the same marker code (Norden UI checked).

### Known
- With the setting off, an undiscovered location shows the game's own undiscovered icon for its type. If Map Marker Framework is set to obscure undiscovered compass markers ([HUD] bObscuredUndiscovered=1 in MapMarkerFramework.ini - Norden UI ships it that way), that framework draws its own "?" instead; set it to 0 to see the type icons.

## 1.2.2 - 2026-11-04 - untested

### Fixed
- The quest list no longer depends on Show Objective as Target or the objectives count: with either off it disappeared, so it could not be used on its own (a player's report).

## 1.2.1 - 2026-10-25 - untested

### Fixed
- **Holding or dragging the Text size and quest-list Position X / Position Y / Max height sliders can no longer crash
  the game.** Each change was applied to the HUD through SKSE's AddTask, whose queue on Skyrim 1.5.97 runs beside the
  UI job that advances the HUD movie, so the compass and quest-list movie calls raced the movie itself - the shape that
  crashed Dragon's Eye Minimap 1.7.5 under a held slider (2026-10-25). The settings page now only flags the change;
  the compass's own per-frame update applies it on the HUD's thread, at most once every 120 ms and always with the
  latest values, so the final value always lands (one UI task does it when the HUD is not updating). Use metric
  units, Save, Reload and Restore defaults go through SKSE's UI task queue instead of AddTask. Same pattern as
  Dragon's Eye Minimap 1.7.6 (commit c23a199). Gate rows scaleform-calls-only-on-the-ui-thread and
  scaleform-helpers-only-on-the-ui-thread pass.
- **A value typed into a slider (Ctrl+click) stays inside the slider's range.** The precise-slider wrapper now passes
  ImGuiSliderFlags_AlwaysClamp and clamps again after the call (gate row precise-sliders-always-clamp; reference
  Dragon's Eye Minimap 7c3ce18).
- **Holding an arrow key on a selected slider now keeps nudging it.** The press that nudged the slider was also a
  keyboard-navigation move, so the menu's focus jumped to the next control and the hold stopped after one step (found
  on Dragon's Eye Minimap's identical slider, test 36ae, 2026-10-24). The slider that takes the arrow now cancels that
  move (ImGui NavMoveRequestCancel, added to the required exports).

## 1.2.0 - 2026-10-23 - working

### Added
- **Text size** slider on the settings page (Compass and markers): scales the text the compass draws - the focused
  marker's name or objective, its distance and the height arrow beside it - from 0.75 to 2.00 (default 1.00, the size
  it has always had). It applies as the slider moves, is saved with Save (`fTextScale` in [Display]), is put back by
  Restore defaults, and the saved size is applied whenever the compass movie is set up. A player could not read the
  compass on a TV (the owner, 2026-10-23). In all eleven languages.
- The text it scales is the movie's focused-marker clip, FocusedMarkerInstance in the shipped compass movies (CNO's
  own and Norden UI's; swf\Compass.as still calls it FocusedMarkerInfo, which is tried second). The first test
  build looked only for FocusedMarkerInfo and scaled nothing (combined run 2026-10-23).
- When the compass movie in the load order has no such clip, the page says so under the slider: "Not available
  with the current compass movie (another UI mod replaces it)."
- The larger text stays on screen: the name sits under the compass, so scaling about the clip's centre pushed it
  off the bottom of the screen at 2.00 (combined run 2026-10-23). The clip now moves up as it grows so the name's
  top edge stays where it is at 1.00, and lifts further by anything that would still fall below the visible frame.
- DevBench `compassnavigationoverhaul.status`: a `textScale` block (the setting, what last reached the movie, and
  whether it did, and the clip it scaled), and `op=textscale value=<0.75..2.00>`, which does what the slider does.

### Fixed
- **A missing or wrong Address Library now gets the Address Library guard's message, not CommonLibSSE-NG's bare box.**
  Hooks.h built HUDMarkerManager UpdateQuests / UpdateLocations / AddMarker, HUDMenu::ProcessMessage, the Compass
  vtable and Compass SetMarkers / Update as static REL::Relocations. The C runtime constructs those while the DLL
  loads - before SKSEPluginLoad - and constructing one opens the Address Library, so the guard never got to run. They
  are now resolved at the start of hooks::Install() (gate row no-address-resolved-at-static-init; the Infinity UI 2.1.3
  fix). No change to what the hooks do.

## 1.1.7 - 2026-10-08 - working

### Fixed
- The focused marker's name and distance label now follows its marker. The plugin called the compass movie's FocusMarker and UpdateFocusedMarker without the marker index the shipped Compass.swf (upstream 2.2.0) reads from those calls, so the movie had no marker to follow and the label stayed at the compass centre while the icon sat 30 to 50 pixels aside; the index is passed again, as upstream 2.2.0 did (the newer movie source ignores the extra argument, so either movie works). Seen in game 2026-10-16. (Added 2026-10-18.)
- Vibrant Map Markers' coloured compass icons are kept (ladydias on Nexus, 2026-10-15: CoMAP, CoMAP Addons, Vibrant Map Markers and its Dear Diary Dark patch; with only this mod some compass icons had colour and others did not, with the original CNO kept and ours overriding it every icon had colour). Vibrant Map Markers ships its own coloured copy of CNO's compass movie at Interface\InfinityUI\HUDMenu\HUDMovieBaseInstance\CompassShoutMeterHolder\Compass.swf (its main file and its Dear Diary Dark Mode / Untarnished UI / Dragonbreaker UI compass files - Nexus 83529 content previews). This package ships the original CNO 2.2.0 Compass.swf at the same path, byte-identical (sha256 8a2f661c...). Installed in place of the original CNO, this mod lands at the bottom of Mod Organizer 2's list, so its uncoloured copy beat VMM's and the location icons drawn by that movie lost their colour, while CoMAP's own icons (VMM's comapresources.swf) kept theirs; merged into the original's slot, above VMM, VMM's copy still won. The installer now asks which compass art to install: this mod's (default) or none, for anyone whose compass mod supplies CNO's Compass.swf. Nothing else changed: the DLLs are the same build. (Added 2026-10-16; not yet tested in game.)
- Location markers no longer vanish while many quests are active (makihaze on Nexus, 2026-10-08: 'limit in 16, The map markers appear again'). The compass's 48 slots are shared and quests are added first; 1.1.6's default quest cap of 48 let quest markers take every slot. uQuestMarkerLimit now defaults to 32, which always leaves 16 for location, enemy and player-set markers (the INI still allows 16-48).

- **The game starts 6 seconds sooner.** `SKSEPluginLoad` slept for 6 seconds, unconditionally, before doing anything (`std::this_thread::sleep_for(6s)`, in from upstream's 2.2.0 update - most likely a wait for a debugger to attach, left in a release build). It is removed. Nothing after it depended on time: SKSE loads plugins one at a time on that thread, the game code patched at load is already unpacked, and the HUD work starts from SKSE and Infinity UI messages sent later. (Added 2026-10-13.)
- **The quest list's Position X, Position Y and Max height now move the list while you change them** on the settings page, instead of only after the next start (they reached the HUD movie once, through its constructor, and never again). The move runs the loaded QuestItemList movie's own constructor again - with the clip put back where it started and its list of on-screen quests kept - so it works the same whichever QuestItemList.swf wins: ours, or Norden UI's restyled one with the same script, and lands exactly where a fresh start with those values would. Press Save to keep the position. (Added 2026-10-13.)
- **Which INI copy is used, with Norden UI:** Norden UI ships its own tuned `CompassNavigationOverhaul.ini` (fPositionX 0.775 against our 0.008), which wins the load order in Mod Organizer 2. The plugin reads and saves the INI through the same game-folder path, which the virtual file system resolves to that winning copy both ways, so a saved position is the one read at the next start. The log now names the quest list position read at start, so a log shows which copy it came from. (Added 2026-10-13.)

### Changed
- The installer (fomod/ModuleConfig.xml, info.xml and the compass art option's file under fomod/option-folders) and the two shipped movies now live in the repository, so the package's installer is built from source and no longer copied from the previous package. (Added 2026-10-18.)
- Every slider on the settings page is a precise slider (rule 68): a keyboard or controller nudge moves one unit of the digit it shows (Position X/Y 0.001, delays 0.01, angles 1) - the arrow-key nudge had moved 0.01 on the three-decimal position sliders. A frame where the slider already moved the value adds no second nudge. (Added 2026-10-13.)
- The settings page has a (?) note under the quest list position sliders, in all eleven languages: the list moves as you change them, and Save keeps the position. (Added 2026-10-13.)

### Added
- DevBench status: markers.lastFrame counts the last frame's quest and location AddMarker offers, accepted and declined, and framesWithLocationsDeclined - so a test shows directly whether quest markers are still crowding out locations. The second half of makihaze's report (the tracked quest's far destination not shown) is NOT addressed yet: it needs the caller of UpdateQuests mapped first; these counters are for that.
- DevBench status: infinityUi.questListMoves counts live quest list moves, with questListMoveScreen (where the list's origin landed on screen after the last one) and lastQuestListMoveSecondsAgo. (Added 2026-10-13.)

### Credit
- Illustar0 (Nexus, 2026-10-10) found the 6-second start-up sleep and asked why it was there.
- blckknight119 (Nexus, 2026-10-11) suggested moving the quest list in game with live updates.

## 1.1.6 - 2026-09-26 - working

### Fixed
- **Quest markers keep their hover details and quest list with Quest Marker Limit Fix installed** (Nexus 189762, AE 1.6.1170 only). That mod swallows every quest AddMarker call and replays the markers it picks straight into the original function, which our call-site hook never sees, so no quest marker ever got its objective, distance or quest list. A declined quest target is now kept with a copy of its position, and at the end of the frame it is matched to the compass slot something else committed it to, then processed as usual. Without such a mod a declined marker matches nothing and is dropped, so nothing changes. Slots this mod committed itself are never matched; a skipped compass frame discards its pending markers.
- **The quest marker cap is raised inside this mod, so Quest Marker Limit Fix is no longer needed.** Its replay passes a pointer into a stack frame that has already returned, so in an interior entered from another interior and after a quest completes the replayed positions stop matching and hover details go missing again. The game's own cap (`cmp [reg+0x14BC], 16` in UpdateQuests) is found by scanning the function rather than by a fixed address and set to `uQuestMarkerLimit` (`[Display]`, 16 to 48, default 48, read at start). A cap already at the target is left alone, an unexpected value is never overwritten, and every outcome is logged and shown by the status tool. With both installed the log warns to remove Quest Marker Limit Fix.

### Changed
- Ships at log level info (`uLogLevel=2`, compiled default to match), the standing default since 2026-09-26. The shipped INI now lives in the repo (`dist\SKSE\Plugins`).
- The DevBench status tool reports `questMarkerLimit` (applied, offset, limit, why) and `questMarkerLimitFix` (detected, reconciled and unmatched counts).

### Known
- On Skyrim 1.7.x, Quest Marker Limit Fix's own check requires the cap to still read 16, so with this mod raising it first that plugin refuses to load and SKSE shows its "incompatible plugin" box naming QuestMarkerLimitFix.dll. That is the intended end state - remove it. On AE 1.6.1170 it still loads and this mod's log warns instead. Setting `uQuestMarkerLimit=16` leaves the game's byte untouched for anyone who wants to keep it.
- This release is the first to ship the Skyrim 1.7 build line (Line-17 in the installer), tested on 1.7.104. The DevBench status tool does not register on that line (the same for every mod of ours on 1.7; DevBench's messaging there is not answered).

### Verified
- AE 1.6.1170 with Quest Marker Limit Fix: 6,420 replayed quest markers matched to their slots, none unmatched; hover text and quest list on screen. Without it: 27 quest markers per frame (1.1.5 on the same save: 16), hover in Dragonsreach and in the Jarl's quarters. SE 1.5.97: 25 per frame, hover on several markers. 1.7.104: cap raised, hover and quest list on screen.

### Credit
- Both fixes are ported from hidden-kc's fork of this mod (github.com/hidden-kc/CompassNavigationOverhaul, their 1.1.2 and 1.1.4, verified in game there on AE 1.6.1170), which is GPL-3.0-or-later like this one. Their distance filter (their 1.1.3) is a separate feature and was not taken.

## 1.1.5 - 2026-09-18 - untested

### Fixed
- **The Address Library guard now runs before SKSE::Init.** CommonLibSSE-NG's Init opens the Address Library itself, so the guard added for a missing file sat after the very call that fails on it and never ran; oproso's log (Perfected Wheeler 1.3.2, 2026-09-18) showed the banner, then CommonLib's bare 'failed to open address library file', and no [AddressLibrary] line. The check is now the first thing after the logger, so a missing file is named - game version, file, folder - and the plugin loads inert.

## 1.1.4 - 2026-09-17 - working

### Added
- **The Address Library check speaks before CommonLib can fail** (oproso on the Nexus page, 16-17 Sep 2026, Fluorine on SteamOS: *"failed to open the address library file"* from this patch and from Wheeler). That line is CommonLibSSE-NG's, raised the first time an address is resolved, and it names neither the file it wanted, the folder it looked in nor the game version it decided on. Before this plugin resolves anything it now writes all of that to its log - runtime and edition, the executable it read them from, the exact file (`versionlib-<v>.bin` for AE, `version-<v>.bin` for SE), the working directory the path is relative to, whether the file is there and whether it is beside the executable instead - and when the file is missing shows a message with the same facts and loads inert so the game continues. `include/AddressLibraryGuard.h` is the shared guard from Wheeler - Refined 1.2.9; `APOCRYPHA_SIMULATE_MISSING_ADDRESS_LIBRARY=1` in the environment drives the failure path for a proof.

## 1.1.3 - 2026-09-16 - untested

### Changed
- Relicensed to GPL-3.0-or-later. The mod links CommonLibSSE-NG and builds against the SKSE Menu Framework header, both GPL-3.0, so the MIT licence it shipped with was never available to it. alexsylex's original MIT notice is preserved in THIRD_PARTY_NOTICES.md, as his licence requires. No code changed.

## 1.1.2 - 2026-09-07 - working

### Added
- The settings page is shown in the game's language: Japanese, Korean, Chinese, Russian, German, French, Spanish, Italian, Polish and Czech translation files ship beside the DLL (Interface/Translations/CompassNavigationOverhaul_<language>.txt) and the page follows the Apocrypha Menu Framework's Language setting; English is the fallback. The framework is looked up by its sort-first name first; compassnavigationoverhaul.status gained op=strings.

## 1.1.1 - 2026-09-01 - working

### Fixed
- The settings menu registers with Apocrypha Menu Framework (AMF) by its real module name,
  with stock SKSE Menu Framework as the fallback - on an AMF stack the page previously never
  registered and the menu was silently absent. Same fix as Dragon's Eye Minimap 1.5.8.
- The .pdb debug symbols now ship inside the main download so Crash Logger can resolve this
  mod's stack frames. There is no separate Debug Symbols download.
- Settings saved in game were lost on reload: Save() wrote the INI with plain file I/O, but Init() and Reload() read it back through INISettingCollection::ReadFromFile, which uses the Win32 profile API that PrivateProfileRedirector hooks and caches - so a reload was served the values from game start, and the Redirector could later flush its stale cache back over the file. Settings are now parsed straight from the INI with plain file I/O and preferred over the collection, which is left holding only the compiled-in defaults; the plugin never hands its INI to the profile API in either direction, so it behaves identically with or without the Redirector installed. Same fix as Dragon's Eye Minimap 1.5.7.

## 1.1.0 - 2026-08-27 - working

### Changed
- published on Nexus 189628 (file_id 795461, MAIN, 2026-08-26); git tag v1.1.0 - LOCKED. Note the tag sits on the commit whose CMakeLists still reads 1.0.10

### Known
- Ships a dedicated CoMAP compatibility patch - hooks::compat::MapMarkerFramework in source/MessageListeners.cpp and include/Hooks.h - gated on CoMAP's own SKSE plugin version. This is why the 2026-08-27 compatibility pass recorded CoMAP as compatible: the integration is deliberate, not incidental. Also carries the rule 6 retroactive renumbering (a v1.0.10 was published before the pre-push hook existed to reject a patch component of 10; sorting 1.0.10 against 1.0.9 as strings puts them in the wrong order).
- LATENT BUG, verified by source inspection 2026-08-27, not yet fixed here: this mod saves its INI with plain file I/O but reads it back through INISettingCollection::ReadFromFile, which uses the Win32 profile API that PrivateProfileRedirector hooks and caches. Under the Redirector a reload is served the values from game start rather than the ones just written - settings appear to save then revert. Worse, once the plugin's INI has been read through that API the Redirector caches it and can write its stale copy back over the file on game-save or exit, losing settings between sessions. Dragon's Eye Minimap 1.5.7 fixed exactly this: prefer values parsed directly from the file in the shared Read<T> helper, and stop calling ReadFromFile so the Redirector never caches our INI at all. CustomDifficultyUI-SMF was fixed earlier and is the precedent.

## 1.0.9 - 2026-08-27 - working

### Changed
- PROGRESS.md in-game test 2026-08-26 - swallow confirmed firing on all four directions, toggle colours confirmed by the author

## 1.0.8 - 2026-08-27 - untested

### Changed
- local package only - no tag; superseded the same development cycle

## 1.0.7 - 2026-08-27 - untested

### Changed
- local package only - no tag; the arrow-key swallow, reverted before 1.1.0

## 1.0.6 - 2026-08-27 - working

### Changed
- published on Nexus 189628 (file_id 795107/795110, OLD_VERSION, 2026-08-25); git tag v1.0.6 - LOCKED, do not renumber

## 1.0.5 - 2026-08-27 - working

### Changed
- git tag v1.0.5 pushed

## 1.0.4 - 2026-08-27 - working

### Changed
- git tag v1.0.4 pushed

## 1.0.3 - 2026-08-27 - working

### Changed
- git tag v1.0.3 pushed; real cause fixed (CoMAP compat patch unchecked failure paths)

## 1.0.2 - 2026-08-27 - failed

### Known
- Ships a dedicated CoMAP compatibility patch - hooks::compat::MapMarkerFramework in source/MessageListeners.cpp and include/Hooks.h - gated on CoMAP's own SKSE plugin version. This is why the 2026-08-27 compatibility pass recorded CoMAP as compatible: the integration is deliberate, not incidental. Also carries the rule 6 retroactive renumbering (a v1.0.10 was published before the pre-push hook existed to reject a patch component of 10; sorting 1.0.10 against 1.0.9 as strings puts them in the wrong order).
- same trampoline crash recurred unchanged - the 1.0.2 fix was a misdiagnosis

## 1.0.1 - 2026-08-27 - failed

### Known
- Ships a dedicated CoMAP compatibility patch - hooks::compat::MapMarkerFramework in source/MessageListeners.cpp and include/Hooks.h - gated on CoMAP's own SKSE plugin version. This is why the 2026-08-27 compatibility pass recorded CoMAP as compatible: the integration is deliberate, not incidental. Also carries the rule 6 retroactive renumbering (a v1.0.10 was published before the pre-push hook existed to reject a patch component of 10; sorting 1.0.10 against 1.0.9 as strings puts them in the wrong order).
- failed to load in game - SKSE/Trampoline.h(287) displacement is out of range, confirmed by a real error dialog

## 1.0.0 - 2026-08-27 - working

### Changed
- git tag v1.0.0 pushed 2026-08-24

