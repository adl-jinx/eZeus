# Apple Silicon development

Run from the root of your checkout on the development branch.

```sh
./scripts/build-dev-macos.sh --run
```

Quit eZeus Dev before relaunching to see changes. Omit `--run` to build and install only.
The script compiles the current working tree, including uncommitted edits. Add new
source files to `eZeus.pro`. The first build takes several minutes. Later builds
reuse objects in `.build/arm64`.

## Local prerequisites

Use Xcode and native Homebrew under `/opt/homebrew`.

```sh
brew install qtbase sdl2-compat sdl3 sdl2_image sdl2_mixer sdl2_ttf dylibbundler
```

The first install expects a working English Zeus + Poseidon installation in
`~/Games/Zeus and Poseidon/app`, with the unpacked eZeus runtime, textures
and both XML files under `app/eZeus`. Keep these files outside Git.
On APFS the script clones the required data once. Changes to either installation
then stay local to that copy.

| Purpose | Location |
| --- | --- |
| Stable launcher | `~/Applications/eZeus.app` |
| Development launcher | `~/Applications/eZeus Dev.app` |
| Development data | `~/Games/eZeus Dev/` |
| Development saves | `~/Games/eZeus Dev/eZeus/Save/` |
| Launch log | `~/Games/eZeus Dev/eZeus/launch.log` |

The development launcher labels the game window **eZeus Dev**. Rebuilds can
replace the entire development `eZeus/Bin` folder. Keep custom content outside
that folder. Settings and saves start fresh and persist across builds.

## Git workflow

Keep `main` aligned with the upstream release you use as a baseline. Start
experiments from `development`. For example, to isolate a UI change, run

```sh
git switch development
git switch -c feature/ui
```

Review `git diff`, stage the intended source files, commit and push with
`git push -u origin HEAD`. Open a pull request targeting the fork's
`development` branch. Use `git fetch upstream` to check for original project
updates and review them before merging.

## Engine reference

Use the [engine map](docs/ENGINE.md) to trace a feature or the [balance settings index](docs/SETTINGS.md) to find a tunable value and its C++ callers. For new content, follow the [building, resource and sprite guide](docs/ADDING_BUILDINGS_AND_RESOURCES.md) and its [sprite-layer reference](docs/SPRITES.md).

## Mod Settings

Open **Mod Settings** on the main menu to edit global values. During a city game,
press **Esc → Mod Settings** to edit the active file. If the adventure already
has a local numbers.txt, this edits that adventure. Otherwise it edits global
values for all adventures without overrides. Hover over the scope label for the path.

- Type to search, or click Search first when editing a value. Use the wheel or
  Prev and Next to page through results. Hover over a name for its configuration key.
- Click a value and type to replace it. Backspace removes one digit. Enter finishes
  editing. Esc cancels the current edit. Right-click a value to undo its pending edit.
- **Edits** filters to pending changes. **Reset** stages the compiled default for
  one row. **Reset all** requires a second click and includes hidden rows.
- **Apply** saves all valid edits and reloads the file. **Close** discards pending
  changes. Values cached by existing units or buildings may only change when new
  objects are created. A valid range does not guarantee balanced gameplay.

Run `./tests/mod-settings.sh` to test the loader and writer against disposable
files. The partial adventure test intentionally exercises missing-key defaults.

## Food spoilage

Open **Mod Settings → Food spoilage**. The two pages cover the master switch
and twelve shelf lives. **Clear** returns to the full settings list. Choose
**Apply** to commit edits to the file indicated at the top of the panel.

| Default shelf life | Goods |
|---|---|
| 2 months | Fish, sea urchins |
| 3 months | Meat from either source, grapes |
| 4 months | Oranges |
| 5 months | Carrots |
| 8 months | Cheese, olives |
| 10 months | Onions |
| Unlimited | Wheat, wine, olive oil |

A month is 30 simulated days. A shelf life of 0 suspends aging for that
commodity. Set **Food spoilage enabled** to 0 to freeze every clock, or 1 to
resume. Reducing a lifetime can expire existing batches on the next game day.

Fresh goods remain usable until the deadline. The city silently removes expired
stock. No notification or waste item is generated. Within an inventory, older
batches go first. Carts, stalls and home pantries retain the original commodity
and age. A processed product starts its own clock. Incoming imports and gifts
start fresh when added to local inventory.

The save version includes batch ages. Use a separate save slot when trying this
build. Older saves start identifiable goods at age zero. An old generic food
count in a cart, stall or house lacks a commodity identity, so those existing
portions remain usable until consumed. Use this build or a compatible newer
build to load saves written with spoilage.

On Apple Silicon run `./tests/food-spoilage.sh` after installing the Dev build.
It uses local textures and an isolated temporary installation to test mixed
loads, FIFO withdrawals, partial deliveries, expiration, processing inputs and
a granary save round trip.

## Granary freshness

Right-click a granary and select **Freshness** above the storage list.
Switch back to **Storage orders** to manage acceptance and capacity.

- **Stock** includes the granary's overflow inventory.
- **Fresh** is average remaining shelf life, weighted by batch quantity.
- **Days left** counts down to the oldest batch's expiry.
- **30d loss** counts stock due to expire within 30 simulated days if unused.
  Yellow values identify stock at risk. Consumption and deliveries can change
  this projection.

Unlimited shelf lives display **Stable**. When spoilage is disabled, deadlines
show **Paused** and projected losses are zero. The information window follows
normal game pause behavior. Close it to advance the city and reopen to inspect
changes. Hover over the column headings for explanations.

## Speed controls

Use the buttons beneath the city status bar or press **1**, **2**, or **3**
(including the numeric keypad) to select **Normal x1**, **Fast x2**, or
**Faster x4**. The selected button is yellow and the adjacent indicator names
the active speed. **P** pauses or resumes. Changing speed while paused selects
the rate to use when play resumes. The existing bracket and keypad plus/minus
shortcuts step through the same three presets.

Speed is saved with the game. Older saved step sizes map to the nearest new
preset. Each frame advances 10, 20 or 40 simulation units, so all three modes
use the same single-pass update order. All timed gameplay, including spoilage,
follows simulation time.

On Apple Silicon, run `./tests/speed-controls.sh /path/to/city.ez` to verify
keyboard and mouse controls, exact simulation steps, pause behavior, and speed
save migration at 800×600 and 1920×1080. The test copies the supplied save into
a disposable installation.

## Salt and preserved food

**Industry → Raw materials → Salt Works** builds a two-by-two shoreline facility
using the existing fishery shoreline placement rules. Its base cost is 80 drachmas,
it needs 12 workers, and full staffing produces 2 salt per 30 simulated days.
Connect it to a road network leading to a warehouse that accepts salt. Salt never
spoils. Salt Works has custom ImageGen salt-pan artwork, a raking worker, and
salt-sack stock overlays. Salt icons, warehouse piles and basic carts use the
same sack artwork rather than wool. Both buildings keep their inventory visible
when shut down; workers appear only while their production conditions are met.

**Industry → Processing → Salted House** uses the custom salt-curing workshop
sprite in `assets/buildings/salting-house/`. Its transparent PNGs match the
winery's two-by-two footprint at all four zoom levels (59×47, 118×94,
177×141, 236×188). The images are embedded in the binary, so no external
texture packs need updating. The empty production base is `empty-master.png`;
`master.png` preserves the first concept with painted-in stock. After editing
the empty base, run
`python3 scripts/prepare-salting-house-sprite.py` (requires Pillow) and rebuild.
Run `python3 scripts/prepare-salt-assets.py` after editing the salt sack,
Salt Works or worker masters. See [sprite layers](docs/SPRITES.md) for placement,
animation and inventory rules. The food-spoilage test also checks the salt
overlays and exports a visual review to `.build/salt-sprite-review/`.
It needs 12 workers and has a base price of 120 drachmas. Each production cycle
consumes **4 fresh fish + 1 salt** or **4 fresh meat + 1 salt** and creates **4 salted
fish** or **4 salted meat**. A fully staffed cycle takes 15 game days by default.
When both recipes are stocked, production alternates. Fresh ingredients can still
spoil while waiting. The building holds four of each ingredient and eight finished
units across both products. Salted food never expires and follows the normal
food route through granaries, vendors and households. Its icons, carts and granary
stacks reuse the existing food textures with dark meat and brown fish tints.

Search for **salt** in Mod Settings to configure either building's enable flag,
base cost, workforce and production rate. Workforce changes apply to new buildings.
Older general-purpose carts gain support for new resources when loaded. Older
warehouse and granary acceptance masks gain the new relevant commodities. Explicit
limits already saved for a commodity are retained.

Saves written by this version include new resource price entries, building types,
and production progress. Keep a separate save slot when trying it and use this
build or a newer compatible build to reload those saves.

## Resource implementation guide

For the ordered resource workflow, code references and an agent handoff template,
start with [Add a resource to eZeus](docs/new-resource/README.md). The series
reflects the current local salt artwork and overlay implementation.
