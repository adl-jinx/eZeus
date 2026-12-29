# Adding a building, resource and its sprites

For an ordered implementation checklist and a reusable agent task brief, follow
the [new-resource steps](new-resource/README.md).

This guide follows the current Salted House and Salt Works implementation. Start
here when designing another building, then use [sprite layers](SPRITES.md) for the
exact salt artwork, coordinates and compositing. [Engine map](ENGINE.md) covers
the broader simulation. These examples describe this working tree, including
local changes; follow the linked code when the implementation changes.

## Choose references before drawing

| Need | Concrete reference | What it shows |
| --- | --- | --- |
| Land-based processing building | [Winery](../buildings/ewinery.cpp) and [processing base](../buildings/eprocessingbuilding.cpp) | A two-by-two building, raw input, output and worker animation |
| Multiple ingredients and products | [Salted House](../buildings/esaltinghouse.cpp) | Separate stock, two recipes, carts, production and inventory layers |
| Shoreline raw-material producer | [Salt Works](../buildings/esaltworks.cpp), [placement](../widgets/egamewidgetbuild.cpp) | Two-by-two shoreline placement, salt production and output cart |
| Building footprint and art | [Winery sprite rectangles](../spriteData/winery30.h), [texture loader](../textures/ebuildingtextures.cpp) | Winery base is 118×94 at tile height 30; the other sizes are in adjacent 15/45/60 headers |
| Individual resource icon | [Resource icon dispatch](../engine/eresourcetype.cpp), [interface texture loader](../textures/einterfacetextures.cpp) | Icons are separate from buildings and warehouse stacks |
| Resource quantities in a warehouse | [Warehouse overlays](../buildings/ewarehousebase.cpp), [warehouse texture loader](../textures/ebuildingtextures.cpp) | Per-bay images, including floor; quantities select different frames |
| Goods in transit | [Basic cart renderer](../characters/ecarttransporter.cpp), [cart loader](../textures/echaractertextures.cpp) | Separate cargo for direction and load level |
| Animated production | [Winery](../buildings/eprocessingbuilding.cpp), [Salted House](../buildings/esaltinghouse.cpp), [Salt Works](../buildings/esaltworks.cpp) | Animation conditions, frame selection and draw order |
| Layer position and transparency | [Salt texture composition](../textures/esalttextures.cpp), [building renderer](../buildings/ebuildingrenderer.cpp), [tile painter](../widgets/etilepainter.cpp) | Canvas size, anchors, isometric offsets and alpha handling |

The local [asset browser](../../eZeus-extracted-assets/index.html) and its
[named resources](../../eZeus-extracted-assets/resources.html) are generated
outside this repository and may need regenerating on another machine. For example,
[wine](../../eZeus-extracted-assets/resources/wine.html) has an icon, four
warehouse quantities and cart loads. The winery is a different asset. Source
frames: `stor_bays` 62–65, `interface_stor_bays` 134 and `cart` starting at 8716.
[Export mappings](../scripts/export-resource-sprites.py) and the generated
`resource-manifest.json` give the atlas and original frame IDs. Original packs
are local game data; keep exported game art out of the repository.

## 1. Define the building and production

1. Decide footprint, placement rules, workers, cost, inputs, outputs, storage
   capacities, recipe duration and what happens at full capacity. Pick an existing
   base class that matches those rules. Salt Works extends
   `eResourceBuildingBase` for a single output; Salted House extends
   `eEmployingBuilding` for multiple inputs and outputs. Winery uses
   `eProcessingBuilding` for its simpler recipe.
2. Add the building type and implementation. Salted House stores amounts in
   `mStock`, exposes `count`, `add`, `take`, `spaceLeft` and `cartTasks`, and
   keeps food freshness in `mFood`. Its `exportStock()` excludes raw ingredients
   from generic food pickup. Its `working()` predicate includes enabled state,
   staffing effectiveness, ingredients and output capacity; both production and
   the worker overlay use it. Treat cart lifetime and food spoilage as simulation
   concerns, not visual effects.
3. Follow the type through [building type and naming](../buildings/ebuilding.h),
   [building behavior and information](../buildings/ebuilding.cpp),
   [availability](../buildings/eavailablebuildings.cpp),
   [cost](../engine/edifficulty.cpp), [labor](../engine/eemploymentdistributor.cpp),
   and the threaded snapshot in [ethreadbuilding.cpp](../engine/thread/ethreadbuilding.cpp).
   Review timed-building registration in `eBuilding::sTimedBuilding` and board
   registration in [egameboard.cpp](../engine/egameboard.cpp); do not assume a
   building advances simply because it renders.
4. Add a mode, menu label, construction, and preview through
   [ebuildingmode](../widgets/ebuildingmode.cpp), [menu](../widgets/egamemenu.cpp),
   [placement](../widgets/egamewidgetbuild.cpp), and
   [preview painting](../widgets/egamewidgetpaint.cpp). Placement must use the
   same footprint and rules as construction; Salt Works uses shoreline checks.
5. Add construction on load in [building reader](../fileIO/ebuildingreader.cpp),
   writer dispatch in [building writer](../fileIO/ebuildingwriter.cpp), and
   matching `read`/`write` in the building. For a changed serialized layout,
   inspect [file format versions](../fileIO/efileformat.h) and existing version
   guards before adding migration. Test old saves as well as a new save with a
   cart in transit. Do not reorder existing serialized enum values or fields.
6. Register new source and headers in both [eZeus.pro](../eZeus.pro) and
   [CMakeLists.txt](../CMakeLists.txt). Search for `saltingHouse` and `saltWorks`
   across `.cpp` and `.h` files to discover additional switches relevant to the
   chosen feature; not all buildings need identical cases.

## 2. Add a resource only if the feature needs one

[eResourceType](../engine/eresourcetype.h) uses bit flags and composite masks.
Preserve existing assignments and inspect masks for food, warehouses, trading
and transport. Trace salt through [resource helpers](../engine/eresourcetype.cpp)
for name, icon, units and price; [storage](../buildings/estoragebuilding.cpp)
and [warehouse](../buildings/ewarehousebase.cpp); [cart transporter](../characters/ecarttransporter.cpp);
[threaded building data](../engine/thread/ethreadbuilding.cpp); and
[employment distribution](../engine/eemploymentdistributor.cpp). If it is food,
check [food stock](../engine/efoodstock.cpp), freshness and granary/vendor
handling. If it can be traded, check the board/campaign resource maps and trade
logic. Save-version migration and acceptance masks are separate from artwork.

A usable resource needs more than an icon: decide how it appears as an individual
UI unit, as one to four warehouse quantities, on carts for each orientation and
load, and as building stock. Salt's generated sack is in
[assets/resources/salt](../assets/resources/salt); the current composition is in
[esalttextures.cpp](../textures/esalttextures.cpp). The wine reference is an
original atlas, while salt is a custom PNG composed with the original empty bay
and cart. Original resources and sprites are not automatically generated by
adding an enum value.

## 3. Prepare the visual layers

1. Gather building, resource, and worker references separately. Choose a matching
   zoom and inspect both individual units and full stacks. For a dynamic scene,
   draw the building base **empty**: permanent resources cannot disappear when
   consumed. Keep master art and prompts, preserve alpha and use clear names.
   Salted House keeps its concept in `assets/buildings/salting-house/master.png`
   and uses `empty-master.png` for its base. Salt Works has its own master;
   worker poses and salt sack have separate masters under `assets/`.
2. Prepare each of the 15/30/45/60 tile-height variants and retain a consistent
   anchor. Salted House follows winery's 59×47, 118×94, 177×141, 236×188 canvas;
   Salt Works is 118×100 at 30. [Preparation scripts](../scripts/prepare-salt-assets.py)
   generate PNG variants and embedded headers. Generated headers are build
   outputs: change masters and rerun scripts rather than editing byte arrays.
   Salt's visible-alpha crop avoids near-transparent stray pixels making the sack
   tiny. Inspect each variant at native resolution as well as enlarged.
3. Embed/load the textures, or use the existing packed-atlas workflow if the
   art is already in the game packs. Salted House loads its embedded PNG via
   [building textures](../textures/ebuildingtextures.cpp) and
   [game texture dispatch](../textures/egametextures.cpp). Custom salt artwork
   is decoded and cached per renderer and zoom by `eSaltTextures`; the renderer
   owns the cache via `eBuildingTextures`. The preparation scripts, not the
   asset browser, control the art included in the executable.
4. Implement `getTexture()` for the base and `getOverlays()` for stock and
   animation. [eBuildingRenderer](../buildings/ebuildingrenderer.cpp) draws the
   base, then overlays in returned order. Salted House draws food, worker, then
   foreground sacks. Always enable overlay drawing if stored stock should remain
   visible while shut down, and gate only the worker on `working()`.
5. Full-size transparent overlay canvases anchored at `{0, 0, ..., true}` are
   an easy way to position in building-relative pixels. Salt stock is laid out in
   `foregroundStock` at the 30 zoom and scaled for the others. For a warehouse,
   include the floor: salt's 58×50 canvas puts the original 58×36 floor 14 pixels
   lower, preserving its bottom anchor. [SPRITES.md](SPRITES.md) explains tile
   coordinates, `fAlignTop`, animation timing and straight-alpha composition.
   `textureTime()` follows render frames, so it can animate while paused.

## 4. Build and verify

On the documented Apple Silicon setup, with Pillow installed in the Python used
for the scripts:

```sh
python3 scripts/prepare-salting-house-sprite.py  # after changing its empty master
python3 scripts/prepare-salt-assets.py           # after changing salt/worker/works masters
python3 scripts/export-resource-sprites.py       # optional local browser export
./tests/food-spoilage.sh
./scripts/build-dev-macos.sh                     # install to eZeus Dev
```

The exporter defaults to `~/Games/eZeus Dev/eZeus` and the sibling
`eZeus-extracted-assets` directory; `--game-data` and `--output` override them.
It reads the installed `interface.e`, `i15.e`, and `i30.e` and source sprite
metadata. Local installation currently lacks the original 45/60 packs: custom
salt icon and sack variants exist at those sizes, but the exporter only builds
original storage/cart examples for 15/30. Exported copies are for reference;
editing them does not change game data or embedded assets.

The existing [salt overlay test](../tests/salt-overlays.cc) covers decoding,
stock changes, output full, disabled/shut-down states, animation frames, all
cart directions, warehouse levels, alpha blending and renderer state. The test
harness saves rendered examples to `.build/salt-sprite-review/`. Recheck the
in-game view for footprint alignment, overlap, zoom and legibility; automated
texture tests cannot establish visual quality. For a new building also verify
menu/preview/placement, road and delivery access, staffing, full and empty
storage, all recipes, shutdown, save/load, old-save migration and a cart in
transit. Restart eZeus Dev after installing to load the new executable.
