# Sky Race feature inventory

What the supplied Storm Hawks Sky Race files show the game could do, what the offline client did at the
starting point, and what is still missing.

- **Baseline:** `8cfa52ad4` (debug menu), before client restoration.
- **Now:** local Windows client, not a live service. The server column describes client expectations, not recovered server behavior.

**159 entries:** 26 baseline · 77 restored · 24 partial · 13 open · 5 absent · 14 server. These are feature counts, not a completion percentage.

The playable sources are in [client](client), the original inputs in [assets](assets), and screenshots in the
[README](README.md#progress--demo). `server/` is reserved for a future service. All game actions run locally.

**Still open:** A5, F10, K4, L3, L4, L5, M5, N9, N11, O6, O7, P11, P13. The detailed tables below distinguish missing implementations from missing content.

## Contents

1. [How to read this](#how-to-read-this)
2. [At a glance](#at-a-glance)
3. [Where to find things in the game](#where-to-find-things-in-the-game)
4. Checklist: [Shell](#a-shell-and-save) · [Pilots](#b-pilot-creation-and-selection) ·
   [On foot](#c-on-foot-movement-and-animation) · [Skyride](#d-skyride-bike-and-plane) ·
   [Camera and input](#e-camera-and-input) · [Town](#f-town-and-interaction) ·
   [Inventory and shops](#g-inventory-outfits-and-shops) · [Races](#h-races-and-pickups) ·
   [Times and rivals](#i-times-rivals-and-ghosts) · [Community](#j-chat-friends-and-trading) ·
   [HUD and menus](#k-hud-menus-and-help) · [Audio](#l-audio) · [Effects](#m-visual-effects) ·
   [World](#n-world-rendering) · [Characters and creatures](#o-species-characters-and-creatures) ·
   [Map kit](#p-maps-and-the-map-kit) · [Online service](#q-online-service)
5. [Supplied but never used](#supplied-but-never-used)
6. [Not in the supplied files](#not-in-the-supplied-files)
7. [Faults in the original scripts](#faults-in-the-original-scripts)
8. [All 106 recovered scripts](#all-106-recovered-scripts)
9. [Limits of the current implementation](#limits-of-the-current-implementation)

## How to read this

| Baseline | Meaning |
|---|---|
| Works | A player could use it at `8cfa52ad4` |
| Partial | Some of it worked, or the logic ran without anything to see |
| Missing | No way to use it |

| Now | Meaning |
|---|---|
| `baseline` | Unchanged since `8cfa52ad4` |
| `restored` | Implemented locally; includes new offline substitutes and developer tools |
| `partial` | Some behavior differs or remains missing; see [limits](#limits-of-the-current-implementation) |
| `open` | Missing from the current client |
| `server` | Needs other people or the lost server; not an offline gap |
| `absent` | The needed content was never supplied |

Rows marked **New** have no counterpart in the original game. They are listed so that additions are not
mistaken for recovered features.

Evidence comes in two forms:

- `client/Avatar:615` is a recovered script and line. Paths are relative to
  [`entities/`](runs/sho-python252-913311e/verified/sources/entities), with `client/Bitcasters/` shortened to
  `Bitcasters/`. The table of [all 106 scripts](#all-106-recovered-scripts) links to each file.
- `bridge/compat.py:335` refers to the old `standalone/` tree **as it was at `8cfa52ad4`**. View it with
  `git show 8cfa52ad4:standalone/bridge/compat.py`.

`python tools/feature_inventory.py` checks that every script is listed and every citation points at a real line.

## At a glance

| Area | Baseline | Main gaps at baseline |
|---|---|---|
| Offline session and saves | Works | Loading and title art |
| Pilot creation and selection | Missing | Only the first saved pilot could be played |
| On-foot animation | Partial | A ten-pose run cycle and one still idle pose |
| Skyride | Partial | Drives, flies and transforms, but with still poses |
| Town | Partial | Vendors and console were visible but could not be used |
| Inventory and shops | Missing | Saved items were kept and drawn, nothing more |
| Solo races | Works | Both courses, laps, pickups, payouts and return to town |
| Times and rivals | Missing | Finish times were not kept |
| Chat, friends, trading | Missing | The original ran all three through the server |
| Audio | Partial | Synthesised effects, no original recordings, no music |
| Effects | Missing | Pickup, boost and dust effects had no visuals |
| World | Partial | Terrain and models drawn; no local lights, grass or placed particles |
| Map kit | Missing | No editor was supplied with the game |
| Online service | Missing | Server scripts were not supplied |

The baseline race claims rest on a recorded run: Saharr in 65.3 s for 105 gold with 2 crystals and 2 boosts,
Cave in 131.7 s for 25 gold, and three clean forfeits (`out/checks/play.json`, a local build output that is not
committed).

## Where to find things in the game

These keys worked at the baseline:

| Key | Action | Key | Action |
|---|---|---|---|
| WASD or arrows | Move, steer | R / C | Saharr / Cave time trial |
| Space | Jump | X | Give up a race |
| B | Mount or dismount | Home | Return to the start point |
| Q | Bike or plane | Enter | Play, accept results |
| E | Dismount | Esc / F1 | Pause / controls |
| Shift | Boost in free ride | F3 / F12 | Debug menu / screenshot |
| I / K | Pitch when flying | | |

New controls. Press **N** in town to return to the roster. Select **New pilot** on the roster to create a character.

| Key | Opens | Rows | Key | Opens | Rows |
|---|---|---|---|---|---|
| N (menu) | Pilots | [B](#b-pilot-creation-and-selection) | L | Racing and times | [I](#i-times-rivals-and-ghosts) |
| I (on foot) | Inventory | [G](#g-inventory-outfits-and-shops) | V / T / F | Walk / turbo / free camera | [C](#c-on-foot-movement-and-animation), [E](#e-camera-and-input) |
| G | Nearest shop | [G](#g-inventory-outfits-and-shops) | F7 | Map kit | [P](#p-maps-and-the-map-kit) |
| Right mouse | Town actions | [F](#f-town-and-interaction) | Enter or H (town) | Community | [J](#j-chat-friends-and-trading) |

Hold **V** to walk, or hold the middle mouse button to look and sidestep with A/D. **F** toggles the free camera
(WASD, Q/E for height, arrows for direction). **F2** recovers position. Press **1–3** to spend a held crystal.

### Map Studio

In town, dismount with **E**, press **F7**, then edit the copy of Saharr, choose **Copy of Cave**, or start a
blank map with **F8**. **O** adds a sample race to an empty course. **F6** saves, **F9** opens a save and
**F11** is Save As. Press **F5** to drive, **R** to retry, **F7** to go back to editing, then **Esc** to clear a
selection or close. Save slots are data-only files under `out/client/profile/kit-01.map` through `kit-12.map`.

| Edit | Keys |
|---|---|
| Fly camera, turn, pan and zoom | WASD, Q/E, right drag, middle drag, wheel |
| Place model, focus selection, duplicate, delete | Insert, F, K, Delete |
| Move, rotate, scale, snap, drop to ground | 1, 2, 3, X, V |
| Gate, crystal, boost, pilot spawn | G, C, B, P |
| Undo and redo | U and Y, or Ctrl+Z and Ctrl+Y |

## Checklist

### A. Shell and save

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| A1 | Start offline without a login | `client/BWPersonality:147-153` | Works. `game.cpp:94` always selects Saharr | `baseline` |
| A2 | Save gold and inventory per pilot | `client/BWPersonality:275-370` | Works for gold. Inventory was preserved but could not be changed. Saves are validated and replaced whole, `bridge/profile.py:283-308` | `baseline` |
| A3 | Loading screen with artwork and progress bar | `Bitcasters/layers/Loading:6-31`, `client/LoadScreenController:8-36` | Missing. A text notice only, `bridge/compat.py:617` | `partial` |
| A4 | Branding banner and splash | `Bitcasters/layers/branding:85-95` | Missing | `partial` |
| A5 | Title menu (have an account, create one, quit) | `Bitcasters/mode/Prelogin:53-81` | Missing. The original could not reach it either: its condition ends in `1 == 0`, `client/BWPersonality:141` | `open` |
| A6 | Quit confirmation | `client/BWPersonality:610-613` | Missing. Esc on the menu quits at once, `client.cpp:129` | `restored` |
| A7 | Return to pilot selection from the world | `Bitcasters/mode/CharSelection:167-169` goes back to login; the world menu only offers Quit, `Bitcasters/mode/mainmenu:6` | Missing | `restored` |

### B. Pilot creation and selection

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| B1 | Choose among up to five pilots | `Bitcasters/layers/CharSelection:93`, `Bitcasters/mode/CharSelection:110-111` | Missing. The first pilot is picked automatically. The script runs, but its layer is a stub, `bridge/compat.py:334-337` | `restored` |
| B2 | Create a pilot with a name of up to 15 characters | `Bitcasters/mode/CharCreation:76-127`, `client/Account:59-69` | Missing. Creation scripts were not embedded, `prepare.py:31-36` | `restored` |
| B3 | Gender | `Bitcasters/layers/CharCreation:199` | Partial. Both could be drawn from a prepared save; no choice in game | `restored` |
| B4 | Hair: bald, normal, mohawk | `Bitcasters/layers/CharCreation:198` | Partial, as B3 | `restored` |
| B5 | Starting outfit: civilian, armour, flight suit | `Bitcasters/layers/CharCreation:197` | Partial, as B3 | `restored` |
| B6 | Six colour sliders: eyes, skin, two hair, two clothing | `Bitcasters/layers/CharCreation:287-293`, `Bitcasters/CharCreationColours:12-70` | Partial. Baked into the actor when assets are prepared, `assets/actors.py:230-238` | `restored` |
| B7 | Six classes: Mechanic, Sharpshooter, Leader, Technician, Navigator, Alchemist | `Bitcasters/layers/CharCreation:200` | Missing. A label only; no script gives a class any effect | `restored` |
| B8 | Species: Human, Merb, Wallop | `Bitcasters/layers/CharCreation:263-266` | Not offered. The original also stops at a "COMING SOON" notice. See [O](#o-species-characters-and-creatures) | `absent` |
| B9 | Random look, random everything | `Bitcasters/layers/CharCreation:268-285` | Missing | `restored` |
| B10 | Live preview that waves, bows, cheers and sulks | `client/CharCreationScene:51-57` | Partial. One still pilot in the menu | `restored` |
| B11 | Delete a pilot | `Bitcasters/mode/CharSelection:190-252` | Missing. The recovered code rewrites every remaining record in flattened form, so it should not be reused as is | `partial` |
| B12 | Appearance updates without preparing assets again | `Bitcasters/CharacterModel:201-246` | Missing. Models were built from the starter pilot | `restored` |

### C. On-foot movement and animation

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| C1 | Run, back up, collide, fall, recover from below the map | `client/BipedPhysics:81-98` | Works | `baseline` |
| C2 | Walk at 1.8 m/s while V is held | `Bitcasters/mode/WorldMode:114-115`, `client/BipedPhysics:17` | Missing. Backing up already used this speed | `restored` |
| C3 | Turbo, 12 times speed (developer toggle) | `client/BipedPhysics:62-63`, `Bitcasters/mode/handlers:100-104` | Missing | `restored` |
| C4 | Sidestep with A and D while the mouse turns | `client/BipedPhysics:43-48`, `Bitcasters/mode/WorldMode:112-113` | Missing. A and D turned the pilot, `bridge/compat.py:464` | `restored` |
| C5 | Smooth run animation | Clip `sprint001` | Partial. Ten baked poses, `assets/actors.py:16` | `restored` |
| C6 | Separate walk and walk-back animation | Clips `walk001`, `walkback001` | Partial. Matched correctly, but drawn with the run poses, `bridge/actors.py:646-652` | `restored` |
| C7 | Idle breathing | Clip `idle001` | Missing. One still pose | `restored` |
| C8 | Longer idle action after five seconds | `client/User:27-38` | Partial. The script fired and nothing moved | `restored` |
| C9 | Gestures: bow, wave, fist pump, defeat | `Bitcasters/mode/WorldMode:193-207`, `client/User:40-50` | Missing | `restored` |
| C10 | Dust and face changes during gestures | `Bitcasters/CharacterModel:294-310`, `client/AnimationWrapper:20-25` | Missing | `partial` |
| C11 | Jump | The script has a `jump()` with no key or physics behind it, `Bitcasters/mode/WorldMode:167-168` | Works, as a native addition, `bridge/compat.py:510-512`. No jump animation | `restored` |
| C12 | Turn-in-place animation | Clips `turnleft001`, `turnright001` | Missing. No script names them | `restored` |
| C14 | Sidestep animation | Male clips `sidestepleft001`, `sidestepright001` | Missing. No script names them. Depends on C4 | `restored` |
| C13 | Footstep sounds in time with the feet | `client/Avatar:392-408` | Works | `baseline` |

Female pilots have no supplied jump, sidestep, throw, slow run, heavy breathing or bike-mounting clip. Any female
version of those actions is an adaptation, not a recovered animation.

### D. Skyride: bike and plane

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| D1 | Mount and dismount anywhere | `Bitcasters/mode/handlers:107-119` | Works | `baseline` |
| D2 | Ride with hover, throttle, brake and steering | `client/BikePhysics:94-138` | Works. The script sets thrust and turn; the mover is a native approximation, `bridge/compat.py:453-526` | `baseline` |
| D3 | Fly, always moving forward | `client/PlanePhysics:77-93` | Works. I and K pitch is an addition | `baseline` |
| D4 | Transform between bike and plane | `client/Avatar:296-325` | Partial. Timing ran correctly; the model switched in one frame | `restored` |
| D5 | Transform animation, 15 frames each way | Clips `bike_to_fly`, `fly_to_bike` | Missing | `restored` |
| D6 | Steering poses for bike and plane | `client/BikePhysics:152`, `client/PlanePhysics:107` | Partial. The whole vehicle rolled instead, `bridge/compat.py:472` | `restored` |
| D7 | Animated engine jets | `Bitcasters/CharacterModel:82-102` | Partial. Jets were present but still | `restored` |
| D8 | Boost | `client/Avatar:603-613` | Works from pickups. Shift in free ride is an addition: the original tied it to race crystals (H8) | `baseline` |
| D9 | Exhaust trails while boosting | `client/Avatar:605-611` | Missing | `restored` |
| D10 | Sand kicked up under the bike | `client/Avatar:342`, `client/Avatar:348` | Missing | `restored` |
| D11 | Animated mounting | Male clips `getonbike001` to `getonbike003` | Missing. No script plays them | `partial` |

### E. Camera and input

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| E1 | Chase camera that avoids walls | `client/Cameras:33-54` | Works, `game.cpp:232-244` | `baseline` |
| E2 | Mouse look, with the pilot facing the view | `Bitcasters/mode/cursor:42-45`, `client/Cameras:36` | Missing | `restored` |
| E3 | Free camera (F) | `Bitcasters/mode/handlers:75-89` | Missing | `restored` |
| E4 | Wider view on foot than when mounted | `client/Cameras:34`, `client/Cameras:42` | Missing. The setting was stored and never drawn, `renderer.cpp:716` | `restored` |
| E5 | Inventory camera facing the pilot | `client/Cameras:57-71` | Missing | `restored` |
| E6 | Left click uses what you are looking at | `Bitcasters/mode/handlers:65-70` | Missing | `restored` |
| E7 | Return to a safe spot | F2, `Bitcasters/mode/handlers:127-134` | Works on Home | `baseline` |

The original had no controller bindings and no key-rebinding screen.

### F. Town and interaction

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| F1 | Endo at two stalls and Arix at one | `client/BWPersonality:584-587`, `client/Vendor:11-12` | Works as scenery | `baseline` |
| F2 | Vendor and console idle animation | `client/Vendor:19-20`, `client/Console:11` | Missing. Still poses | `restored` |
| F3 | Pick targets within 10 metres | `client/Avatar:387-391`, `client/User:82-88` | Partial. Selection code existed with nothing connected to it, `bridge/compat.py:132-152` | `restored` |
| F4 | Name tags and "Right-click to…" prompts | `client/Vendor:58`, `client/Console:38`, `Bitcasters/mode/WorldMode:404-409` | Missing | `restored` |
| F5 | Right-click ring menu for the target | `Bitcasters/mode/WorldMode:378-402`, `Bitcasters/layers/circle_menu:67-92` | Missing | `partial` |
| F6 | Highlight the selected character | `Bitcasters/CharacterModel:166-195` | Missing | `partial` |
| F7 | Side bar: menu, inventory, chat, actions, help | `Bitcasters/layers/leftgui:6-31` | Missing | `restored` |
| F8 | Race console starts either course | `client/Console:47-52`, `client/Console:66-67` | Partial. R and C started races from anywhere | `restored` |
| F9 | "Race anyone" broadcast from the console | `client/Console:52`, `Bitcasters/mode/WorldMode:231-232` | Missing. Needs other players | `server` |
| F10 | Vendor costume variants | `client/Vendor:23-24` | Missing. The scripts only place the default | `open` |

### G. Inventory, outfits and shops

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| G1 | Inventory screen with 12 bag icons and gold | `Bitcasters/layers/inventory:53-60`, `Bitcasters/layers/inventory:90-111` | Missing | `restored` |
| G2 | Wear an outfit; the old one returns to the bag | `Bitcasters/mode/Inventory:42-87` | Missing | `restored` |
| G3 | Take off an outfit and return to the base look | `Bitcasters/mode/Inventory:89-134`, `client/Avatar:139-172` | Missing | `restored` |
| G4 | Worn clothes, dyes and metal trim shown on the pilot | `common/InventoryItem:127-134`, `Bitcasters/CharacterModel:281-289` | Partial. The starter save's outfit was baked in, `assets/actors.py:371-383` | `partial` |
| G5 | 100 outfits from 1,000 to 4,440 gold | `common/items:6-480` | Partial. Validated in saves only | `restored` |
| G6 | Buy from a vendor's 15-item stock | `Bitcasters/mode/ShopMode:672-742`, `Bitcasters/mode/ShopMode:239-274` | Missing | `restored` |
| G7 | Different stock for Endo and Arix | `Bitcasters/mode/ShopMode:353-356` | Missing | `restored` |
| G8 | Sell for half price | `Bitcasters/mode/ShopMode:641-670` | Missing | `restored` |
| G9 | Price, description and coloured icon for each item | `Bitcasters/GUI/Inventorybutton:37-90`, `common/items:481-484` | Missing | `restored` |
| G10 | "Not enough gold" message | `client/Avatar:659-662` | Missing | `restored` |
| G11 | More bag pages after the first 12 slots | `common/InventoryItem:16-22` | Missing. The recovered screen draws only page one, so slots past 12 were hidden there too | `partial` |
| G12 | Weapons, tools and socketed parts | Descriptions only, `common/items:483-484`; sockets, `common/InventoryItem:106-119` | Missing. All 100 items are shirts and only one of 16 wear slots has a name, `common/InventoryItem:9-14` | `absent` |

Of the 100 outfits, 91 use at least one trim piece that was supplied for men but not for women. The original skips
missing pieces silently (`Bitcasters/CharacterModel:284-289`), so female pilots show less trim by design of the data.

### H. Races and pickups

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| H1 | Tent City (Saharr) course, two laps | `client/RaceInfo:222-231` | Works | `baseline` |
| H2 | The Tunnels (Cave) course, one lap | `client/RaceInfo:232-241` | Works | `baseline` |
| H3 | Ready, set, go countdown | `client/RaceInfo:425`, `client/RaceInfo:518-553` | Works | `baseline` |
| H4 | Placement by time, with 100, 75, 50 or 25 gold | `client/RaceInfo:487-503`, `client/RaceInfo:663-673` | Works. Paid once, and only after the finish gate, `bridge/racing.py:271-284` | `baseline` |
| H5 | Results screen | `client/RaceInfo:683-688` | Works | `baseline` |
| H6 | Give up without a payout | `Bitcasters/mode/RaceMode:117-120` | Works, without the original's confirmation. The recovered scoring would have paid quitters; the bridge refuses it | `baseline` |
| H7 | Two crystals and two boosts in Saharr | `client/RaceInfo:361-368` | Works. Crystals return after 10 seconds, `client/Race_Crystal:98` | `baseline` |
| H8 | Store three crystals and fire them as boosts with 1, 2, 3 | `Bitcasters/mode/RaceMode:30-32`, `Bitcasters/mode/handlers:26-37`, `Bitcasters/layers/RaceStatus:62-71` | Missing. Slots were filled by the server; the offline code counts crystals for gold instead | `restored` |
| H9 | Pickups in the Cave | The offline section is empty, `client/RaceInfo:369-371` | None, matching the source. Any Cave pickup is new content | `absent` |
| H10 | Visible crystal and booster motion | `client/Race_Crystal:12-17`, `client/Race_Boost:18` | Missing. Still poses | `restored` |
| H11 | Pickup burst, flash and sparkle | `client/Race_Crystal:103-133`, `client/Race_Boost:82-83` | Missing. Timers ran with no visuals | `restored` |
| H12 | Route guidance and course radar | None | Works. **New**, `route.hpp:44-67` | `baseline` |
| H13 | Custom courses with gates and pickups | None | Missing. **New** | `restored` |

### I. Times, rivals and ghosts

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| I1 | Leaderboard for each course | `Bitcasters/mode/Leaderboard:12-34`, `Bitcasters/layers/Leaderboard:51-64` | Missing. The original asked the server; times were never saved locally | `restored` |
| I2 | Personal best | The server kept race results, `res/entities/defs/Racetrack.def` | Missing | `restored` |
| I3 | Head-to-head race against another player | `client/RaceInfo:254-257`, `client/Avatar:278-279` | Missing. The recovered code refuses to run it offline | `server` |
| I4 | Opponent dots on the race map | `Bitcasters/mode/RaceMode:37-40` | Missing. Needs other racers | `server` |
| I5 | Race a recorded ghost of a saved run | None | Missing. **New**, as an offline stand-in for I3 | `restored` |

A local ghost or time list compares pilots saved on this computer. It does not recover head-to-head racing or the
original online standings, which are lost with the server.

### J. Chat, friends and trading

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| J1 | Preset phrase menu (no free typing) | `Bitcasters/mode/chat:6-15`, `Bitcasters/mode/WorldMode:259-271` | Missing | `restored` |
| J2 | Chat log, 30 lines, that folds away and blinks | `Bitcasters/layers/ChatConsole:84-168` | Missing | `partial` |
| J3 | Speak to everyone, one person or all friends | `common/Util:12-14`, `Bitcasters/mode/WorldMode:21-28`, `Bitcasters/mode/WorldMode:53-55` | Missing | `restored` |
| J4 | Friends list: add and remove | `client/Avatar:453-490` | Missing | `partial` |
| J5 | Friends' online status | `client/Avatar:460-463` | Missing. Nobody else is online in a local game | `server` |
| J6 | Trade up to four items each, with both sides accepting | `Bitcasters/mode/Trading:11-105`, `Bitcasters/layers/trade:46-55` | Missing | `restored` |
| J7 | Icons above players who want to talk, trade or race | `Bitcasters/layers/target:6-29`, `client/Avatar:445-451` | Missing | `server` |
| J8 | Walk up to someone who wants to talk | `client/Avatar:435-443` | Missing | `server` |
| J9 | Messages and offers left for another saved pilot | None | Missing. **New**: replaces live delivery between pilots on one computer | `restored` |

Everything here is local. A restored panel passes messages and items between pilots saved on this computer and must
not suggest that a remote player is present.

### K. HUD, menus and help

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| K1 | Race timer, lap and pickup counts | `Bitcasters/layers/RaceStatus:73-74` | Works, with native artwork | `baseline` |
| K2 | Pilot name and gold | `Bitcasters/layers/PlayerStatus:86-90` | Works | `baseline` |
| K3 | Painted minimap for town and both courses | `Bitcasters/layers/PlayerStatus:64-86` | Partial. A drawn radar in races and a compass in town, `hud.cpp:292`, `hud.cpp:342` | `restored` |
| K4 | Health gauge | `Bitcasters/layers/PlayerStatus:6-9` | Missing. Decoration only: no script changes it | `open` |
| K5 | Sound on or off, remembered | `client/Sound:19-33`, `Bitcasters/mode/mainmenu:7` | Missing | `restored` |
| K6 | Remember login name | `Bitcasters/mode/mainmenu:7` | Not useful without a login | `server` |
| K7 | Help listing the keys and how to race | `client/KeyHandler:66-97` | Partial. A controls page on F1, `hud.cpp:432-457` | `restored` |
| K8 | Original panels, buttons and lettering | 109 named sprites in `res/gui/common.bsd`, three sheets in `res/gui/maps` | Missing. The native HUD is original drawing in a similar style | `partial` |
| K9 | Button tooltips | `Bitcasters/GUI/Tooltip:8-58` | Missing | `partial` |
| K10 | Debug menu | None | Works. **New**, `debug_menu.cpp` | `baseline` |

### L. Audio

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| L1 | Engine, transform, boost, crystal and footstep effects | `client/Sound:59-86` | Partial. Right moments, synthesised sound, `audio.cpp:35-55` | `restored` |
| L2 | Original recordings | 16 waves in `res/audio/SHOsound_bank00.fsb` | Missing. The bank was not read | `partial` |
| L3 | Music for town and both courses | `client/Sound:36-47` | Missing. Requests were ignored, `audio.cpp:431` | `open` |
| L4 | Finish fanfare | `client/RaceInfo:626-627` | Missing. Treated as music | `open` |
| L5 | Chickens in town | Event `chickens` in `res/audio/SHOsound.fev` | Missing. No script plays it | `open` |
| L6 | Jump, countdown and go cues | None | Works. **New**, `audio.cpp:49-51` | `baseline` |

### M. Visual effects

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| M1 | Crystal pickup model and particles | `client/Race_Crystal:20-26` | Missing | `partial` |
| M2 | Boost flash: ground posts and air ring | `client/Race_Boost:25-30` | Missing | `partial` |
| M3 | Skimmer trails and sand | `client/Avatar:347-349` | Missing | `partial` |
| M4 | Particle system files | 50 XML files: 41 in `res/particles`, 6 in `res/vfx/particles`, 3 in `big_res_packed/particles` | Missing. No particle renderer; the bridge only tracked when an effect was active, `bridge/actors.py:315-329` | `partial` |
| M5 | Bloom | `client/BWPersonality:81-84` | Missing. The setting was accepted and ignored, `bridge/compat.py:301-304` | `open` |

Native effects drawn for M1 to M3 can match the timing and colours. They do not run the original particle files, so
M4 stays separate.

### N. World rendering

| ID | Feature | Original evidence | Baseline | Now |
|---|---|---|---|---|
| N1 | Terrain, painted ground and holes | 400 Saharr and 225 Cave terrain blocks | Works, `assets/terrain.py:440-441` | `baseline` |
| N2 | Placed models: 1,590 in Saharr, 1,679 in the Cave | Space `.chunk` files | Works, `assets/world.py:62-90` | `baseline` |
| N3 | Collision with authored geometry | Collision data in `.primitives` | Works | `baseline` |
| N4 | Sun, shadow, haze and sky | `res/environments/sky_desert.xml` | Partial. A fixed look, not read from the file, `renderer.cpp:301-310` | `partial` |
| N5 | Lamps: 69 point, 3 pulsing, 1 spot in Saharr; 509 point in the Cave | Space `.chunk` files | Missing. The Cave was lit like the outdoors | `restored` |
| N6 | Baked lighting on indoor models | Indoor `.cdata` files | Missing, `assets/terrain.py:441` | `restored` |
| N7 | Five lens flares in Saharr | Space `.chunk` files | Missing | `partial` |
| N8 | Eight placed smoke and sand sources in Saharr | Space `.chunk` files | Missing | `partial` |
| N9 | Desert grass | `res/environments/flora.xml` | Missing | `open` |
| N10 | Animated scenery | 82 placements in Saharr, 37 in the Cave: signs, track walls, chickens, Wallops, crossbows | Missing. Placed in their rest pose | `restored` |
| N11 | Moving and scrolling textures | Material files with a U or V transform | Partial. Frozen at the first instant, `assets/mesh.py:311-314` | `open` |

There is no day and night cycle to recover: the supplied sky file sets an hour length of zero, which holds the time
at about 15:27. Neither space contains a water object.

### O. Species, characters and creatures

| ID | Feature | What was supplied | Baseline | Now |
|---|---|---|---|---|
| O1 | Human pilots | Both bodies, two hairstyles each, 17 male and 8 female trim pieces. 22 male and 12 female animations | Partial, see C and G | `partial` |
| O2 | Playable Wallop | A male body, head, hair and two shop idles. No walk, run or riding clip, and no female | Vendor only | `absent` |
| O3 | Playable Merb | A name and an icon, no model | None | `absent` |
| O4 | Ten background Wallops in Saharr | Placed in the map | Partial. Drawn but still (N10) | `restored` |
| O5 | Fourteen chickens in Saharr | Model with `longidle`, `peck` and `flapandfall` | Partial. Drawn but still (N10) | `restored` |
| O6 | Patrol bike guard | `client/Guard:11-20`, `res/entities/defs/Guard.def` lists patrol nodes | Missing. Never spawned by the client, and its patrol logic ran on the server | `open` |
| O7 | Aerrow and Piper | Models and textures in `res/exported` | Missing. No script refers to them and they have no animation | `open` |

"Aerrow" and "Piper" above are the only series characters found as models. Endo and Arix are the only named
characters in the scripts.

### P. Maps and the map kit

The original editors were not supplied. The whole kit is **New**, and builds on the supplied map data.

| ID | Feature | Baseline | Now |
|---|---|---|---|
| P1 | Open either original map for editing without changing the original files | Missing | `restored` |
| P2 | New empty map with ground | Missing | `restored` |
| P3 | Select, move, turn, copy and delete models | Missing | `restored` |
| P4 | Place models from a palette of supplied scenery | Missing | `restored` |
| P5 | Undo | Missing | `restored` |
| P6 | Set the start point | Missing | `restored` |
| P7 | Lay out race gates, crystals and boosts | Missing | `restored` |
| P8 | Save and load in slots, with damaged files refused | Missing | `restored` |
| P9 | Test the map with real collision, then return to editing | Missing | `restored` |
| P10 | Sculpt or paint terrain | Missing | `partial` |
| P11 | Edit lights, particles, grass or sky | Missing. Depends on N4 to N9 | `open` |
| P12 | Share maps as files between players | Missing | `partial` |
| P13 | Write maps back to the original `.chunk` format | Missing | `open` |

Custom courses pay no gold, so they cannot be used to bypass the original economy.

### Q. Online service

The client scripts call a server that was not supplied. Its interface can be read from `res/entities/defs`, but not
its behaviour. No row here is an offline gap.

| ID | Service | Client side | Interface definitions | Now |
|---|---|---|---|---|
| Q1 | Accounts, login, terms of service | `Bitcasters/mode/Login:15-71`, `Bitcasters/mode/AccountCreation:12-65` | `Account.def`, `AccountRequester.def` | `server` |
| Q2 | Pilots stored on the server | `client/Account:35-111` | `Account.def` | `server` |
| Q3 | Seeing and tracking other players | `client/Avatar:416-433` | `Avatar.def`: `getPos`, `tellPositionTo` | `server` |
| Q4 | Matchmaking and shared race results | `client/RaceInfo:699-738` | `Race.def`, `RaceManager.def`, `Racetrack.def` | `server` |
| Q5 | Chat, friends and trade delivery | `client/Avatar:453-595` | `Avatar.def`: `yell`, `sendMessage`, `addFriend`, `acceptTrade` | `server` |
| Q6 | Server-side gold and stock checks | `client/Avatar:546-662` | `Avatar.def`: `checkGold`, `sell`; `Vendor.def`: `windowShop`, `sellTo` | `server` |
| Q7 | Updates and patching | None in the scripts | None | `server` |

`Location`, `Race`, `RaceManager`, `Racetrack` and `Spacestarter` have definitions but no client script. They ran only
on the server.

## Supplied but never used

These files exist, but no recovered script plays or places them. They show unfinished or cut ideas. They are not
evidence of a working feature.

| Content | Files | Note |
|---|---|---|
| Swords, crossbow, arrow | `res/equipment/weapons` | Placed as scenery in Saharr. No combat code exists |
| Wrench | `res/equipment/misc` | Scenery in both maps |
| Throwing | Male clip `throw001` | No throwing code |
| Projectile and explosion | `res/vfx/vfx-projectile-001.model`, `res/vfx/vfx-explosion001.model` | No code or placement |
| Slow run, heavy breathing | Male clips `run001`, `idleheavybreath001` | Never requested |
| Vehicle lean | Skimmer clips `leanleft`, `leanright` | Scripts use `left` and `right` |
| Second shop idle | Wallop clip `anim_wallop_m_idleshop001` | Vendors use the other clip |
| Console power up and down | `lists.model` clips `activate`, `deactivate` | The script holds a placeholder, `client/Console:12` |
| Left and right ground boosts, air track walls | `res/environments/shared/tracks/power ups` | Useful for the map kit |
| Jet speed changes | Thrust jet clips `slowspeed`, `boosttransition`, `boostspeed` | Scripts only play `mediumspeed` |
| Blue thruster | `res/vehicles/vfx/vfx-thruster-blue.model` | Not attached to the skyride |

## Not in the supplied files

| Missing | Why it matters |
|---|---|
| Server scripts (`base` and `cell`) | True online play cannot be recovered, only rebuilt |
| `short_track` map | Named with a start position in `client/BWPersonality:463`; no such space was supplied |
| Merb models; Wallop movement animation | Species choice cannot be completed from original content |
| Female versions of nine male trim pieces | See section G |
| Weapon or tool items | Descriptions and models exist, item records do not |
| World, model and particle editors | The map kit is a new tool |
| Missions, levels, combat, mounts other than the skyride | No script describes them. "Level 1" is fixed text, `Bitcasters/layers/inventory:87` |

## Faults in the original scripts

Worth knowing before reusing recovered code. The recovered files themselves are never edited.

| Script | Fault |
|---|---|
| `Bitcasters/mode/handlers:92-97` | Dismount (E) calls `user.alight()`, which `client/User` does not define. The baseline uses a working call instead |
| `Bitcasters/mode/CharCreation:17-26` | New pilots start with nothing equipped and no gold, although `client/BWPersonality:540-548` says creation gives them a starting outfit. The online path did, `client/Account:77-84` |
| `Bitcasters/mode/CharCreation:76-127` | Adds the pilot to the save even after the account object rejects a blank or duplicate name |
| `Bitcasters/mode/CharSelection:124-137` | A delayed refresh reloads every pilot and skips the five-pilot limit |
| `Bitcasters/mode/ShopMode:506-511` | Stock depends on the vendor's entity number, so it is stable only until the vendor is created again, for example after a race |
| `Bitcasters/mode/WorldMode:150` | Entering the world calls the server for a gold check, so this mode cannot run offline as written |
| `Bitcasters/mode/Trading:97-105` | Updates only from server replies |
| `client/RaceInfo:636-691` | Works out and pays placement gold for a forfeit too. The bridge blocks it |
| `client/BWPersonality:585` | Places Endo exactly on the player's start point. The renderer hides him while he blocks the view, `renderer.cpp:736` |

## All 106 recovered scripts

Every script was checked against its original bytecode
([report](runs/sho-python252-913311e/verified/report.json)). That proves the source is faithful, not that the feature
works.

| Baseline use | Count | Meaning |
|---|---|---|
| Runs | 34 | Embedded unchanged and seen loading in the baseline check |
| Stand-in | 11 | A smaller local version answers under the same name or role |
| Not used | 50 | Offline feature or its interface was not present |
| Online | 8 | Only useful with the server |
| Tool | 3 | Developer or build helper; nothing for players to miss |

### Entities and engine scripts

| Script | Baseline use | Role and gap | Rows |
|---|---|---|---|
| [client/Account](runs/sho-python252-913311e/verified/sources/entities/client/Account.py.txt) | Online | Server account and pilot list; its name checks inform B2 | Q2, B2 |
| [client/AccountRequester](runs/sho-python252-913311e/verified/sources/entities/client/AccountRequester.py.txt) | Online | Account registration | Q1 |
| [client/AnimationWrapper](runs/sho-python252-913311e/verified/sources/entities/client/AnimationWrapper.py.txt) | Runs | Loaded for crystal pickups; gesture effects unused | C10, H11 |
| [client/Avatar](runs/sho-python252-913311e/verified/sources/entities/client/Avatar.py.txt) | Runs | Pilot life cycle, transform, boost. Trade, chat and friends paths idle | C, D, J |
| [client/BikePhysics](runs/sho-python252-913311e/verified/sources/entities/client/BikePhysics.py.txt) | Runs | Bike thrust, turning and engine sound | D2, D6 |
| [client/BipedPhysics](runs/sho-python252-913311e/verified/sources/entities/client/BipedPhysics.py.txt) | Runs | Walk and turbo not reachable | C1-C4 |
| [client/Blank](runs/sho-python252-913311e/verified/sources/entities/client/Blank.py.txt) | Not used | Empty placeholder entity; nothing to restore | - |
| [client/BWMath](runs/sho-python252-913311e/verified/sources/entities/client/BWMath.py.txt) | Runs | Math names | - |
| [client/BWPersonality](runs/sho-python252-913311e/verified/sources/entities/client/BWPersonality.py.txt) | Runs | Start-up, world entry, gold and saves | A1, A2, F1 |
| [client/Cameras](runs/sho-python252-913311e/verified/sources/entities/client/Cameras.py.txt) | Runs | Called, but the native camera decides the view | E1, E4, E5 |
| [client/CharCreationScene](runs/sho-python252-913311e/verified/sources/entities/client/CharCreationScene.py.txt) | Stand-in | Still preview, `bridge/compat.py:340` | B10 |
| [client/ConnectionManager](runs/sho-python252-913311e/verified/sources/entities/client/ConnectionManager.py.txt) | Runs | Offline constructor and scene only; no connection offered | A1, Q1 |
| [client/Console](runs/sho-python252-913311e/verified/sources/entities/client/Console.py.txt) | Runs | Visible, not usable | F8, F9, I1 |
| [client/DummyPhysics](runs/sho-python252-913311e/verified/sources/entities/client/DummyPhysics.py.txt) | Runs | Holds the pilot during countdown and results | H3 |
| [client/Guard](runs/sho-python252-913311e/verified/sources/entities/client/Guard.py.txt) | Not used | Patrol bike | O6 |
| [client/I18N](runs/sho-python252-913311e/verified/sources/entities/client/I18N.py.txt) | Online | Terms and privacy text for registration | Q1 |
| [client/KeyHandler](runs/sho-python252-913311e/verified/sources/entities/client/KeyHandler.py.txt) | Stand-in | Native input replaces it, `bridge/compat.py:355`; help text lost | K7 |
| [client/keys](runs/sho-python252-913311e/verified/sources/entities/client/keys.py.txt) | Runs | Key numbers | - |
| [client/LoadScreenController](runs/sho-python252-913311e/verified/sources/entities/client/LoadScreenController.py.txt) | Runs | Progress ran without a screen | A3 |
| [client/NetInfo](runs/sho-python252-913311e/verified/sources/entities/client/NetInfo.py.txt) | Runs | Latency log; no value offline | - |
| [client/Physics](runs/sho-python252-913311e/verified/sources/entities/client/Physics.py.txt) | Runs | Chooses the movement controller | C, D |
| [client/PlanePhysics](runs/sho-python252-913311e/verified/sources/entities/client/PlanePhysics.py.txt) | Runs | Flight thrust and turning | D3, D6 |
| [client/RaceInfo](runs/sho-python252-913311e/verified/sources/entities/client/RaceInfo.py.txt) | Runs | Solo races; head-to-head refused | H, I3 |
| [client/Race_Boost](runs/sho-python252-913311e/verified/sources/entities/client/Race_Boost.py.txt) | Runs | Works; flash not drawn | H7, M2 |
| [client/Race_Crystal](runs/sho-python252-913311e/verified/sources/entities/client/Race_Crystal.py.txt) | Runs | Works; burst not drawn | H7, M1 |
| [client/Sound](runs/sho-python252-913311e/verified/sources/entities/client/Sound.py.txt) | Runs | Effects heard; music and on/off setting not reachable | L, K5 |
| [client/SpaceViewer](runs/sho-python252-913311e/verified/sources/entities/client/SpaceViewer.py.txt) | Stand-in | Plain local entity holds the menu camera, `bridge/compat.py:255-256` | - |
| [client/Startup](runs/sho-python252-913311e/verified/sources/entities/client/Startup.py.txt) | Runs | Imported only; its loading display was not shown | A3 |
| [client/User](runs/sho-python252-913311e/verified/sources/entities/client/User.py.txt) | Runs | Vehicle changes and idle action; gestures not reachable | C8, C9, D1 |
| [client/Vendor](runs/sho-python252-913311e/verified/sources/entities/client/Vendor.py.txt) | Runs | Visible, not usable | F1-F5, G6 |

### Bitcasters library

| Script | Baseline use | Role and gap | Rows |
|---|---|---|---|
| [Bitcasters/\_\_init\_\_](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/__init__.py.txt) | Runs | Package | - |
| [Bitcasters/CharacterModel](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/CharacterModel.py.txt) | Stand-in | Looks stored, not applied live, `bridge/actors.py:566` | B12, F6, G4 |
| [Bitcasters/CharCreationColours](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/CharCreationColours.py.txt) | Not used | Palettes were copied into `assets/actors.py:209-220` | B6 |
| [Bitcasters/Const](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/Const.py.txt) | Runs | Settings and the online test | - |
| [Bitcasters/doc](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/doc.py.txt) | Tool | Prints documentation in a developer console | - |
| [Bitcasters/Math](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/Math.py.txt) | Runs | Matrix helpers | - |
| [Bitcasters/OfflineSave](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/OfflineSave.py.txt) | Not used | Shared inventory save | A2, G2 |
| [Bitcasters/ParticleEffect](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/ParticleEffect.py.txt) | Runs | Imported only | C10, M4 |
| [Bitcasters/RepeatedTask](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/RepeatedTask.py.txt) | Runs | Timers | - |

### Modes

| Script | Baseline use | Role and gap | Rows |
|---|---|---|---|
| [mode/\_\_init\_\_](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/__init__.py.txt) | Stand-in | Empty package, `bridge/compat.py:429` | - |
| [mode/AccountCreation](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/AccountCreation.py.txt) | Online | Registration form | Q1 |
| [mode/CharCreation](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/CharCreation.py.txt) | Not used | Saves a new pilot | B2 |
| [mode/CharSelection](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/CharSelection.py.txt) | Runs | First pilot only; new and delete not reachable | B1, B11 |
| [mode/chat](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/chat.py.txt) | Not used | Phrase list | J1 |
| [mode/cursor](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/cursor.py.txt) | Stand-in | Remembers the mode; no mouse look, `bridge/compat.py:95-107` | E2 |
| [mode/handlers](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/handlers.py.txt) | Runs | Mount, transform and return used; other actions not reachable | C3, E3, E6, H8 |
| [mode/Inventory](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/Inventory.py.txt) | Not used | Wear and take off | G1-G3 |
| [mode/Leaderboard](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/Leaderboard.py.txt) | Not used | Requests standings | I1 |
| [mode/Loading](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/Loading.py.txt) | Stand-in | Transition without a screen, `bridge/compat.py:390` | A3 |
| [mode/Login](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/Login.py.txt) | Online | Login form | Q1 |
| [mode/mainmenu](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/mainmenu.py.txt) | Not used | World menu entries | K5, K6 |
| [mode/Mode](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/Mode.py.txt) | Runs | Base class | - |
| [mode/Prelogin](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/Prelogin.py.txt) | Runs | Only its offline account is used | A1, A5 |
| [mode/racemenu](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/racemenu.py.txt) | Not used | Race menu entries | H6, K5 |
| [mode/RaceMode](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/RaceMode.py.txt) | Stand-in | Shared local mode, `bridge/compat.py:366` | H6, H8, I4 |
| [mode/ShopMode](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/ShopMode.py.txt) | Not used | Offline buying and selling | G5-G10 |
| [mode/Trading](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/Trading.py.txt) | Not used | Trade session | J6 |
| [mode/WorldMode](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/mode/WorldMode.py.txt) | Stand-in | Shared local mode, `bridge/compat.py:366` | C9, F, J |

### Layers

| Script | Baseline use | Role and gap | Rows |
|---|---|---|---|
| [layers/\_\_init\_\_](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/__init__.py.txt) | Stand-in | Empty package | - |
| [layers/AccountCreation](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/AccountCreation.py.txt) | Online | Registration layout | Q1 |
| [layers/branding](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/branding.py.txt) | Not used | Partner logos | A4 |
| [layers/branding_splash](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/branding_splash.py.txt) | Not used | Opening logos | A4 |
| [layers/CharCreation](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/CharCreation.py.txt) | Not used | Creation choices and names | B2-B9 |
| [layers/CharSelection](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/CharSelection.py.txt) | Not used | Pilot list; a generic local layer answered instead | B1 |
| [layers/ChatConsole](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/ChatConsole.py.txt) | Not used | Chat log and friends list | J2, J4 |
| [layers/circle_menu](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/circle_menu.py.txt) | Not used | Ring menus | C9, F5 |
| [layers/dialog](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/dialog.py.txt) | Not used | Messages and confirmations | A6, G10 |
| [layers/Factory](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/Factory.py.txt) | Stand-in | Builds two stub layers and the race summary, `bridge/compat.py:334`, `bridge/racing.py:304` | H5, K8 |
| [layers/help](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/help.py.txt) | Not used | Help pages | K7 |
| [layers/inventory](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/inventory.py.txt) | Not used | Inventory layout | G1 |
| [layers/Leaderboard](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/Leaderboard.py.txt) | Not used | Standings layout | I1 |
| [layers/leftgui](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/leftgui.py.txt) | Not used | Side bar | F7 |
| [layers/Loading](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/Loading.py.txt) | Not used | Loading artwork | A3 |
| [layers/Login](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/Login.py.txt) | Online | Login layout | Q1 |
| [layers/MainMenu](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/MainMenu.py.txt) | Not used | Menu frame | K5 |
| [layers/PlayerStatus](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/PlayerStatus.py.txt) | Not used | Name, minimap, health art | K2-K4, I4 |
| [layers/Prelogin](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/Prelogin.py.txt) | Not used | Title menu | A5 |
| [layers/RaceStatus](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/RaceStatus.py.txt) | Not used | Timer and crystal slots; native HUD shows the counts | H8, K1 |
| [layers/rectangle_menu](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/rectangle_menu.py.txt) | Not used | List menus | J1, K5 |
| [layers/resizable_tooltip](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/resizable_tooltip.py.txt) | Not used | Large tooltip | K9 |
| [layers/shop](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/shop.py.txt) | Not used | Shop layout | G6 |
| [layers/summary](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/summary.py.txt) | Not used | Results layout; native results screen shown | H5 |
| [layers/target](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/target.py.txt) | Not used | Player name and request icons | F4, J7 |
| [layers/target_npc](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/target_npc.py.txt) | Not used | Vendor and console prompt | F4 |
| [layers/Tooltip](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/Tooltip.py.txt) | Not used | Small tooltip | K9 |
| [layers/tos_pp](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/tos_pp.py.txt) | Online | Terms and privacy reader | Q1 |
| [layers/trade](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/layers/trade.py.txt) | Not used | Trade layout | J6 |

### Interface toolkit

A native interface replaces this toolkit's purpose. These scripts are gaps only if the original artwork is rebuilt (K8).

| Script | Baseline use | Role and gap | Rows |
|---|---|---|---|
| [GUI/\_\_init\_\_](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/__init__.py.txt) | Not used | Package | K8 |
| [GUI/Button](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Button.py.txt) | Not used | Buttons and toggles | K8 |
| [GUI/Checkbox](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Checkbox.py.txt) | Not used | Check boxes | K8 |
| [GUI/Clickable](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Clickable.py.txt) | Not used | Clicks and the click sound | K8, L1 |
| [GUI/Component](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Component.py.txt) | Not used | Layout and sprites | K8 |
| [GUI/Draggable](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Draggable.py.txt) | Not used | Dragging | K8 |
| [GUI/Gauge](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Gauge.py.txt) | Not used | Progress and health bars | A3, K4 |
| [GUI/Inventorybutton](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Inventorybutton.py.txt) | Not used | Coloured item icons | G9 |
| [GUI/Label](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Label.py.txt) | Not used | Text | K8 |
| [GUI/MouseEventHandler](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/MouseEventHandler.py.txt) | Not used | Mouse routing | K8 |
| [GUI/Slider](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Slider.py.txt) | Not used | Sliders | B6 |
| [GUI/TextField](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/TextField.py.txt) | Not used | Text entry | B2 |
| [GUI/Tooltip](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Tooltip.py.txt) | Not used | Tooltip timing | K9 |
| [GUI/Viewport](runs/sho-python252-913311e/verified/sources/entities/client/Bitcasters/GUI/Viewport.py.txt) | Not used | Scrolling and fades | K8 |

### Shared and build scripts

| Script | Baseline use | Role and gap | Rows |
|---|---|---|---|
| [common/InventoryItem](runs/sho-python252-913311e/verified/sources/entities/common/InventoryItem.py.txt) | Runs | Reads and writes items; changing them not reachable | G2-G4, G12 |
| [common/items](runs/sho-python252-913311e/verified/sources/entities/common/items.py.txt) | Runs | Catalogue | G5 |
| [common/prettyprint](runs/sho-python252-913311e/verified/sources/entities/common/prettyprint.py.txt) | Tool | Formats data for logs | - |
| [common/Util](runs/sho-python252-913311e/verified/sources/entities/common/Util.py.txt) | Runs | Constants | - |
| [generate_xml](runs/sho-python252-913311e/verified/sources/entities/generate_xml.py.txt) | Tool | Built the server definitions | - |

## Limits of the current implementation

| ID | What differs |
|---|---|
| **A3** | Authored art; transition bar is timed, not measured load progress. |
| **A4** | The supplied key art and logos are drawn, not the original sequence. |
| **B11** | Reversible archive, not permanent deletion. Names and possessions are reserved. |
| **C10** | Facial expressions change; the original gesture dust is missing. |
| **D11** | The stationary mount plays getonbike001. Moving or transforming overrides it. |
| **F5** | Target actions use a compact menu instead of a ring. |
| **F6** | The selected actor and the action are labeled, but not outlined on the model. |
| **G4** | Female rigs have eight of the 17 original trim locations. |
| **G11** | The scrolling grid exposes the whole bag rather than the original pages. |
| **J2** | The tray blinks for pending mail and the log folds into the Community panel. Not the original console layout. |
| **J4** | Local saved pilots only. No live presence or server synchronization. |
| **K8** | Original map, buttons, splash, holders, clothing and loading sprites; native panel layouts and fonts. |
| **K9** | The town buttons, gear and editor tools show hover help; not all legacy controls do. |
| **L2** | The local bank supplies 13 non-musical events. Music is excluded. |
| **M1** | Original animated pickup mesh and timed native particles, not the original particle engine. |
| **M2** | Original models with native flash effects in place of the original particle engine. |
| **M3** | Projected particles follow movement; unlike scene geometry they can show through walls. |
| **M4** | The client implements selected emitters, not a general particle runtime. |
| **N4** | Authored sky, sun and ambient data. Compass direction, haze and a modest indoor fill are approximations. |
| **N7** | Five original flare placements with estimated fade distances. |
| **N8** | Seven static emitters. The eighth requires motion. |
| **O1** | Original rigs; missing female motions retargeted for jump, sidestep and mounting, and missing trim skipped. |
| **P10** | Move or tint tiles and texture kit ground; no terrain brush or sculpting. |
| **P12** | Exchange the data-only kit files manually. No network sharing. |

Runtime evidence: `python -I -B client/check.py` builds the client and runs component and isolated game tests.
Look in `out/checks/play.json` for the game module list, capture hashes, actual payouts, recorded opponents and
private profile checks. The two-person trade and editor sequence uses a disposable roster, restarts, reloads the
saved course and completes it without rewards. Tests cover representative scenarios, not every cosmetic or slot.

The current build embeds 37 verified modules. It adds the original phrase tree, character colour palette and shop
module to the 34 listed as **Runs** at baseline. Original scripts are unchanged. The local menus, map tools,
recorded opponents and native rendering are new code. Human pilots have both authored and adapted motions;
our retargeted female jump, sidestep and mount are not newly discovered original clips.
