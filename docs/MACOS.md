# macOS (Apple silicon)

An unofficial port of [gdsolver](https://github.com/gdsolver/gdsolver) v0.10.0, under its own mod ID (`gdsolver-mac.solver`), as upstream asked of a Mac
fork ([its permission](UPSTREAM_PERMISSION.md)). MIT, as upstream. Report its problems here, not upstream.

Built for **Geometry Dash 2.209 for macOS, arm64, Steam build 26002420** (Geode calls it 2.2091) and **Geode 6.0.0 or newer**. Apple silicon only: the raw
addresses were read from the arm64 half of the executable. On any other build of the game the mod stays off and says so (`exe_guard.hpp`, by LC_UUID).

## Where the code differs from upstream

The solver itself is upstream's. The Mac code sits beside it behind `GEODE_IS_ARM_MAC`, `GEODE_IS_MACOS` or `GDSOLVER_MAC_ARM64`, so searching for those three
names finds nearly all of it, and `git diff b177d75 -- src` shows every line. Good places to start: `gd_offsets.hpp` (how the addresses are written down),
`exe_guard.cpp` (why the mod stays off on another build) and `hooks_system.cpp` (what is held back while the bot plays).

- `gd_offsets.hpp`: no raw member offsets on macOS. Each is `offsetof` of the bindings' member; `gd_offsets_check.cpp` holds the layout to the class
  sizes the game's own `create()` functions allocate and to fields read off its code.
- `gd_offsets.hpp`, `gd_globals.hpp`: five global addresses, each with the function it was found in.
- `mac_typeinfo.cpp`: type records of nine trigger classes that the bindings cannot emit.
- `hooks_system.cpp`: `GameStatsManager::storeUserCoin` is hooked by address; the two focus hooks are on, so a solve goes on in the background.
- `hooks_player.cpp`: `postCollision` is not hooked (no address). It only bracketed two cfg traces.
- `updater.cpp`: the self-updater is not compiled on the Mac, and its settings and menu button are gone. The port sends and downloads nothing.
- `hooks_system.cpp`: `PlatformToolbox::reportAchievementWithID` is held too, a second block in front of Steam's achievements.
- `gd_compat.hpp`: cfg `quitwhendone` ends the process with `_exit`; the game's own exit did not end it inside a level.
- `qolmod_compat.hpp`: seven of QOLMod's hooks are off while the bot plays (below).
- `mod.json`: the replay panel's key is G, not Tab, which opens QOLMod's menu.
- The keyboard HUD is used, not Android's touch pad.

## The bindings

Build with geode-sdk/bindings at 761093a or newer, not upstream's d14587b. The older one holds wrong Apple silicon addresses, two of them for functions
this mod hooks: `LevelPage::onPlay` (the main levels' play button: the play menu never opened) and `DS_Dictionary::saveRootSubDictToCompressedFile` (one of
the save blocks). The newer one names three members differently (`po_members.inc`); their places are the same.

`uishow=button:page`, `button:info` and `button:edit` in autorun.cfg (with `enabled=0` and `level=`) open the game's level screen, press its real play
button and report whether the menu came up. Run them after any change of bindings: runs driven by `levels=` never press that button.

## Beside QOLMod

QOLMod 3.0.0-beta.7 loses its trajectory node when one `PlayLayer` replaces another, as a heavy level's solve does. One of its hooks then crashes the
game and six skip the game's own function. This mod turns those seven off for a level the bot plays and back on at the next level entered by hand.
Leave QOLMod's Show Trajectory, and any hack that changes physics or speed, off while solving.

## The safety parts

Kept as upstream has them: while the bot drives, the level's record, achievements, statistics, coins, save writes and network requests are held, and
replays carry the bot label. `GJGameLevel::rollSession`, which files away the player's last play session when a level is entered after a break, has no Mac
address in the bindings, so it is hooked by address (m1 0x4d83e8, `hooks_system.cpp`). As on Android, one Windows-only hook has no counterpart
(`GDFileWriter::writeAtomic`): it writes platformer saves, a mode the solver does not play.

The cfg keys `progblock`, `netblock` and `saveblock` can switch these off only in a build made with `GDSOLVER_TEST_INSTRUMENTS`.

## What is not there

- The loading window during a section search, and the diagnostics that read Windows byte offsets.
- The crash guard around the draw (Windows SEH).

## Building

`build-mac.sh`, which names what it needs.
