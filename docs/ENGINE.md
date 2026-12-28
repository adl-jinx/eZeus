# eZeus engine map

[Build and run](../DEVELOPMENT.md) · [204 balance settings](SETTINGS.md) · [Source tree](../)

**Start with one olive press.** You can change its production period without compiling, change its cost with a small C++ edit, then follow a cart to learn how the engine finds resources. This gives you three experiments with the same building and a clear way to measure each one.

This map describes the development branch at `0110fc2f`. It covers the major systems and traces representative paths through the source. It is a reading guide, not a gameplay test report.

## Choose a starting point

| If you want to change… | Start here | Check next |
|---|---|---|
| Production, travel times, unit stats | [Settings index](SETTINGS.md) | Click a direct use to see when the value is read |
| Building prices, fire risk, tax effects | [edifficulty.cpp](../engine/edifficulty.cpp) | Base values and difficulty multipliers are separate |
| Housing growth and services | [ehousebase.cpp](../buildings/ehousebase.cpp), [esmallhouse.cpp](../buildings/esmallhouse.cpp), [eelitehousing.cpp](../buildings/eelitehousing.cpp) | [City coverage and population](../engine/eboardcity.cpp) |
| Jobs and wages | [Employment distributor](../engine/eemploymentdistributor.cpp), [wage rates](../engine/ewagerate.cpp) | [Employment data](../engine/boardData/eemploymentdata.cpp), city monthly updates |
| Storage and distribution | [Storage](../buildings/estoragebuilding.cpp), [warehouse](../buildings/ewarehouse.cpp), [granary](../buildings/egranary.cpp) | [Cart actions](../characters/actions/ecarttransporteraction.cpp) |
| Trade and diplomacy | [Trade post](../buildings/etradepost.cpp), [trader](../characters/etrader.cpp) | [World cities](../engine/eworldcity.cpp), [world board](../engine/eworldboard.cpp) |
| City AI | [Player monthly decisions](../engine/eboardplayer.cpp#L18) | [Plans, districts and buildings](../engine/ai/), city `buildScheduled` |
| Battles and invasions | [Soldiers](../characters/esoldier.cpp), [banners](../characters/esoldierbanner.cpp), [fight action](../characters/actions/efightaction.cpp) | [Missiles](../missiles/), [invasion event](../gameEvents/einvasionevent.cpp), [invasion handler](../einvasionhandler.cpp) |
| Gods, heroes and monsters | [Gods](../characters/gods/), [heroes](../characters/heroes/), [monsters](../characters/monsters/) | [Quests](../engine/egodquest.cpp), [events](../gameEvents/), [sanctuary logic](../buildings/sanctuaries/) |
| Terrain, placement, map editor | [Tile](../engine/etile.cpp), [terrain](../engine/eterrain.cpp), [map generator](../engine/emapgenerator.cpp) | [Editor tools](../widgets/egamewidgetbuild.cpp#L354), [editor settings](../widgets/eeditorsettingsmenu.cpp) |
| Camera, zoom and overlays | [Game widget](../widgets/egamewidget.cpp), [paint routine](../widgets/egamewidgetpaint.cpp#L316) | [Isometric projection](../widgets/etilepainter.cpp#L104), [minimap](../widgets/eminimap.cpp) |
| Menus, statistics, tooltips | [Widget tree](../widgets/ewidget.cpp), [game menu](../widgets/egamemenu.cpp) | [Data panels](../widgets/datawidgets/), [info panels](../widgets/infowidgets/), [more info](../widgets/moreinfo/) |
| Campaigns and victory conditions | [Campaign](../engine/ecampaign.cpp), [episode](../engine/eepisode.cpp), [goals](../engine/eepisodegoal.cpp) | [Board goal evaluation](../engine/egameboard.cpp#L2925), [sample adventures](../Adventures/) |

## What runs each frame

```mermaid
flowchart TD
    A["main.cpp · SDL and runtime data"] --> B["eMainWindow::exec"]
    B --> C["Poll SDL input and dispatch to active widget"]
    C --> D["eWidget::paint"]
    D -->|city view| E["eGameWidget::paintEvent"]
    E --> F["Schedule board updates and finish worker tasks"]
    F --> G{"Simulation enabled?"}
    G -->|yes| H["eGameBoard::incTime"]
    G -->|no| I["Deferred cleanup"]
    H --> I
    I -->|top speed, up to 5 passes| F
    I --> J["Draw tiles, entities and UI"]
    D -->|other screens| K["Menu or other widget"]
    K --> L["Present frame, run queued slots, sleep"]
    J --> L
    L --> B
```

[main.cpp](../main.cpp#L102) initializes SDL, image, audio and font support, resolves game paths and checks texture files. [eMainWindow](../emainwindow.cpp#L556) owns the outer loop. [eWidget](../widgets/ewidget.cpp#L214) routes painting and input to the active tree. In the city view, **painting drives simulation**.

- [The gate](../widgets/egamewidgetpaint.cpp#L381) checks pause, lock, message box, info panel and the child count excluding tips. If a custom panel freezes the city, inspect this condition first. Frame counters, worker completions and cleanup can still run while paused.
- [Speed presets](../widgets/egamewidget.h#L301) are 2, 10, 25, 50, 100 and 100 simulation units. The last preset can run five passes, waiting for workers between passes. [The outer loop](../emainwindow.cpp#L556) targets 20 frames per second. Raising that cap alone can accelerate the economy. Measure in game days when comparing mods.
- [The board tick](../engine/egameboard.cpp#L2246) checks the year boundary for autosave, processes planned actions and disasters, updates active cities and players, and handles calendar transitions. [Later in the tick](../engine/egameboard.cpp#L2430) it advances non-soldiers, soldiers, timed buildings, spawners and missiles, then checks goals periodically and distributes employees. A new mechanic that depends on deliveries should account for carts running before buildings.

## Where state belongs

| Scope | Responsibility |
|---|---|
| [Campaign](../engine/ecampaign.h#L156) | Parent and colony boards, episode sequence and campaign data. Start at [startEpisode](../engine/ecampaign.cpp#L542) to trace transitions. |
| [Game board](../engine/egameboard.h) | Map, calendar, entity registries, city and player lists, tasks and goals. A board can hold multiple cities. |
| [Board city](../engine/eboardcity.cpp#L92) | Local population, coverage, events, resources and employment. See [boardData](../engine/boardData/) for finance, heat map, husbandry and population structures. |
| [Board player](../engine/eboardplayer.cpp) | Player funds, debt and monthly AI decisions. Pass the correct player ID for payments and city ID for local effects. |
| [World board](../engine/eworldboard.cpp) | Relationships and world-level calendar changes. The [world map widget](../widgets/eworldmapwidget.cpp) presents them. |
| [Game widget](../widgets/egamewidget.h) | What the player is viewing, selecting or placing. Keep rules that must also apply to AI and loaded games in the simulation. |

## Three experiments with one olive press

### 1. Tune production without compiling

Quit Dev. Back up `~/Games/eZeus Dev/eZeus/numbers.txt` and change the existing line from `olive_press_processing_period_i "20000"` to `olive_press_processing_period_i "10000"`. Reopen Dev and build a **new** press. Compare produced oil over the same number of game days with constant staffing, olives and output space. Restore the original line afterward.

[The loader](../enumbers.cpp#L259) writes defaults for an empty map. A [campaign-specific numbers.txt](../engine/ecampaign.cpp#L267) takes precedence. Its missing keys fall back to compiled defaults, so a partial campaign file can mask global edits. Native campaigns look under `eZeus/Adventures/<name>/`, imported campaigns under `Adventures/<name>/` at the game root. The [press constructor](../buildings/eolivepress.cpp) passes the period to [the processing building](../buildings/eprocessingbuilding.cpp#L30), which stores it. A new press avoids ambiguity when a save reconstructs buildings before reloading campaign settings.

[Production](../buildings/eprocessingbuilding.cpp#L57) adds elapsed units times effectiveness. When the counter exceeds the threshold, the building subtracts a period, checks raw stock and consumes inputs according to accepted output. Halving the period may expose a delivery bottleneck. Check [cart tasks](../buildings/eprocessingbuilding.cpp#L96) before changing pathfinding.

### 2. Change a price in C++

[The base price is 45](../engine/edifficulty.cpp#L77). Change only that case on a feature branch, rebuild with `./scripts/build-dev-macos.sh --run`, then compare the menu quote and treasury deduction at two difficulties. [buildingCost](../engine/edifficulty.cpp#L378) rounds the scaled price and has a separate temple rule. The other olive press case in this file concerns risk.

### 3. Follow a building from menu to save

1. [Menu entry](../widgets/egamemenu.cpp#L466) → [building mode](../widgets/ebuildingmode.cpp) → [placement](../widgets/egamewidgetbuild.cpp#L1584). The footprint appears in placement and construction. Check the preview in [paint](../widgets/egamewidgetpaint.cpp) too.
2. [Board registration](../engine/egameboard.cpp#L1959) adds the object to the board and city. Only types accepted by `eBuilding::sTimedBuilding` enter the timed list. [Building updates](../buildings/ebuilding.cpp#L2341) apply shared hazards and dispatch `timeChanged`.
3. Check [availability](../buildings/eavailablebuildings.cpp), [labor](../engine/eemploymentdistributor.cpp), [AI district plans](../engine/ai/eaidistrict.cpp), [worker representation](../engine/thread/ethreadbuilding.cpp) and [textures](../textures/ebuildingtextures.cpp).
4. Follow [writer dispatch](../fileIO/ebuildingwriter.cpp#L143), [reader dispatch](../fileIO/ebuildingreader.cpp#L302) and [processing state](../buildings/eprocessingbuilding.cpp#L110). Test with a cart in transit and raw stock in the press.

For a new type, run `git grep -in olivepress -- '*.cpp' '*.h'` and classify the matches before copying a class. A new resource is wider in scope. [Resource types](../engine/eresourcetype.h) are bit flags, including composite masks for food, warehouses, trading and transport. Check all masks and preserve existing bit assignments.

## Walkers and worker threads

[Characters](../characters/echaracter.cpp#L214) advance a running action. A finished action is cleared and the character leaves its tile. For a stalled cart, inspect [the job](../characters/actions/ecarttransporteraction.cpp) and [the movement request](../characters/actions/emovetoaction.cpp#L16) separately.

1. `eMoveToAction::start` builds walkability rules and a destination, queues an [ePathFindTask](../epathfindtask.cpp#L43) and can install a wait action.
2. [The pool](../engine/ethreadpool.cpp#L25) starts two to four workers. A task runs against [thread board data](../engine/thread/). A known end uses [eKnownEndPathFinder](../engine/eknownendpathfinder.cpp). A destination predicate uses [ePathFinder](../engine/epathfinder.cpp). Review [walkability](../characters/actions/walkable/) and [road distance](../ewalkablehelpers.cpp) before changing either search.
3. [handleFinished](../engine/ethreadpool.cpp#L144) drains completed tasks, calls `finish()`, then deletes them. Success can install [a path action](../characters/actions/emovepathaction.cpp). Test removal of a road or destination while the request is pending. Check task relevance and failure callbacks before touching the live board.
4. For new actions, inspect [the creator](../characters/actions/echaracteractioncreator.cpp) and [base serialization](../characters/actions/echaracteraction.cpp#L53). For entity lifetime, read [pointer helpers](../pointers/), [registration](../engine/egameboard.cpp#L1928) and [deferred cleanup](../engine/egameboard.cpp#L2627).

## Adventures, events and saves

- **Native adventures** use [eCampaign::load](../engine/ecampaign.cpp#L479) and `Adventures/<name>/<name>.epak` under the eZeus runtime. Original adventures enter through [readPak](../engine/ecampaignreadpak.cpp#L1288) and [pak readers](../pak/). Changing an importer affects future imports. Retest a fresh adventure as well as an existing save.
- **Scheduled events** flow from [city time](../engine/eboardcity.cpp#L220) to [the event list](../engine/egameevents.cpp#L23) to [handleNewDate](../gameEvents/egameevent.cpp#L301). The trigger condition uses `date > mNextDate`. Check warnings, repetitions, consequences and episode-completion events separately. Extend [the factory](../gameEvents/egameevent.cpp#L85), [editor selection](../widgets/eeventselectionwidget.cpp#L106) and [event panels](../widgets/eventwidgets/) together.
- **Player notifications** use [event IDs](../engine/eevent.h), [payloads](../engine/eeventdata.h) and [widget handlers](../widgets/egamewidgetevents.cpp). Changing a notification alone leaves the underlying scheduled event intact.
- **Saves** start with [eMainWindow::saveGame and loadGame](../emainwindow.cpp#L252). The stream contains the `eZeus.ez` header, game widget settings and campaign. Compare [campaign read](../engine/ecampaign.cpp#L305) with [write](../engine/ecampaign.cpp#L418), then [board read](../engine/egameboardread.cpp) with [write](../engine/egameboardwrite.cpp) and [city read](../engine/eboardcityread.cpp) with [write](../engine/eboardcitywrite.cpp). The reader reconstructs typed entities and resolves deferred references through `handlePostFuncs()`.
- **Format changes** require matching field order, stable serialized IDs and defaults for older files. Add a version before `nextVersion` in [efileformat.h](../fileIO/efileformat.h) and guard reads like [the cart target](../characters/actions/ecarttransporteraction.cpp#L330). The loader warns about newer versions and continues. Keep test saves separate from stable saves.

## Runtime files and source layout

[egamedir.cpp](../egamedir.cpp) resolves paths from the executable. In the Dev installation, the game root is `~/Games/eZeus Dev/` and the executable lives in `eZeus/Bin/`. A runtime `zeus_path.txt` can override the original data path. Rebuilding replaces binaries when needed. The development data is copied on first install only.

| Area | How to use it |
|---|---|
| [textures](../textures/), [binary loader](../ebinaryimageloader.cpp), [texture wrapper](../etexture.cpp) | Trace a texture request from a building through the texture collection to a runtime pack. Startup requires `interface.e` and at least one enabled size pack. |
| [spriteData](../spriteData/), [offsets](../offsets/), [textureTemplates](../textureTemplates/) | Look here for sprite tables, positional metadata and texture definitions. For a misplaced overlay, check the building's offsets and tile size first. |
| [Language](../elanguage.cpp#L34), [text](../text/), [fonts](../fonts/) | The running game reads `Zeus_Text.xml`, `Zeus_MM.xml` and `Text/language.txt` from its runtime. Verify the Dev copy when testing text edits. |
| [Audio](../audio/), [sounds](../audio/esounds.cpp), [music](../audio/emusic.cpp) | Trace playback and cue selection here. Original audio stays in the local game root. |
| [Sanctuary layouts](../sanctuaries/), [pyramids](../buildings/pyramids/), [spawners](../spawners/) | Separate text layouts, multi-part construction and map spawn points. |
| [qmake](../eZeus.pro), [CMake](../CMakeLists.txt), [scripts](../scripts/) | The Dev script uses qmake. Register new translation units in both build lists. At this revision 694 of 695 tracked C++ implementations are listed. [eeventtimewidget.cpp](../widgets/eeventtimewidget.cpp) is an unfinished stub omitted by both. |

## How to verify a mod

1. Start a feature branch from `development`. Keep one unchanged scenario and record the difficulty, speed and baseline result.
2. For code edits, quit Dev and run `./scripts/build-dev-macos.sh --run`. For data edits, change the Dev runtime copy and restart. Check `~/Games/eZeus Dev/eZeus/launch.log` if startup fails.
3. Compare equal game dates at normal and maximum speed. Pause, open a panel and resume. Test a blocked road, an empty store and a full destination for logistics changes.
4. Save mid-action, quit, reload and continue through a month boundary. Exercise an older **copy** of a save for persistence changes. Test both a new episode and a resumed campaign for campaign changes.
5. Review `git diff` and `git status --short`. Commit source and documentation only. Keep game data and saves local.
