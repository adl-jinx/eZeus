# Building sprites and resource overlays

For numbered implementation steps and an agent handoff, start with the
[new-resource guide](new-resource/README.md).

For the complete workflow from placement to save/load, see [Adding a building, resource and its sprites](ADDING_BUILDINGS_AND_RESOURCES.md).

The winery separates its static building from its worker animation. The base is
`fWinery`; twelve frames in `fWineryOverlay` are selected using `textureTime()`.
Its production overlay is enabled when the building is enabled and has raw
material. Its painted amphorae and other static props are part of the base art;
the winery does not have a general automatic inventory overlay.

Warehouse stock is a separate system: `eWarehouseBase::getSpaceOverlays()` picks
a resource image for each occupied bay, with four visual quantities. The renderer
does not infer resource piles from a building's inventory. Each building must
provide those layers through `getOverlays()`.

## The salt buildings

Salted House now has an empty base. Its original concept, with permanent sacks
and fish, is preserved as `assets/buildings/salting-house/master.png`; the active
base is `empty-master.png`. Resources are supplied by runtime layers:

| State | Visible layer |
| --- | --- |
| No stock | Empty troughs and clear foreground |
| Salt in storage | One to four open salt sacks in the foreground |
| Fresh fish or meat | Food units in the front trough |
| Preserved fish or meat | Tinted food units in the rear trough |
| Producing | Four-frame raking worker |
| Disabled, unstaffed, missing ingredients, or output full | Worker hidden; stored resources remain visible |

The worker's condition is the same `working()` predicate used by production:
staffing, enabled settings, at least one salt, four fresh fish or meat, and room
for the four-unit output batch. Inventory layers query current `count()` values
every draw. Deliveries, ingredient consumption and spoilage therefore change the
display immediately, without extra save data. Preserved products use one visible
bundle per two units, up to four bundles for a single product.

Salt Works uses a separate empty salt-pan base, with one to four sacks for its
eight-unit output capacity. Its worker is visible while staffed, enabled and not
full. Both buildings keep overlay rendering enabled even when shut down so stock
does not disappear. No stock or workers are painted permanently into either base.

## Coordinates and timing

`eBuildingRenderer` draws the base, then the overlays in their returned order.
`eOverlay::fX` and `fY` are offsets in isometric tile coordinates, not screen
pixels. `fAlignTop=true` anchors the bottom of the overlay at its tile position.
The default alignment instead uses the overlay's top-left corner.

The custom salt layers use transparent canvases exactly the size of their
building base, with `fX=0`, `fY=0`, and `fAlignTop=true`. This lets their artist
positions be specified in pixels at tile height 30 and scaled consistently across
all four zooms. Salted House is 118×94 at that zoom; Salt Works is 118×100.

The worker uses `(textureTime()/6)%4`, six animation ticks per pose.
`textureTime()` combines the board frame with the building's existing random
phase. Like the winery, this visual animation follows render frames and can
continue while simulation time is paused. An idle production state removes the
worker layer. Stock layers are independent of the animation phase.

## Resource art and caching

Salt has its own generated open-sack master under `assets/resources/salt/`.
It supplies UI icons, warehouse quantities, the cargo on all eight basic-cart
directions, and the stock at the two salt buildings. Original empty cart and
warehouse-bay artwork is reused for the vehicle and floor; wool cargo is not.
Food units are taken from the installed game's interface atlas.

Salt uses tightly cropped visible-alpha bounds so stray near-transparent pixels
cannot shrink the subject. At tile height 30 the resource sack is 22×22, the
building-stock sack is 18×18, and a warehouse stack uses a 58×50 canvas matching
the full wine stack. The original 58×36 warehouse floor is shifted down by 14
pixels within that canvas, preserving its world-space anchor. Quantity layouts
stay centred; foreground stock is drawn after workers so it has correct depth.

The named resource exporter exposes the original atlas frames under ordinary
goods names. For example, the original wine storage frames are `stor_bays` frames
62–65, its UI icon is `interface_stor_bays` frame 134, and its cart loads begin at
`cart` frame 8716. They are separate from the `winery` production-building art.
Run `python3 scripts/export-resource-sprites.py` (requires Pillow) to export icons,
warehouse quantities and cart loads to the local `eZeus-extracted-assets` folder,
with a `resources.html` index and a `resource-manifest.json` mapping to originals.

`eSaltTextures` caches compositions per renderer and zoom, owned by
`eBuildingTextures`. Layers are composed on RGBA surfaces and uploaded once.
Their translucent edge colours are converted to straight alpha before upload,
avoiding dark fringes from intermediate render targets on SDL2-compat's software
backend. Composition does not change the live renderer's viewport, clip, target,
scale or draw colour.

Generated masters and the exact built-in ImageGen prompts are kept under
`assets/buildings/`, `assets/resources/salt/` and `assets/workers/salt/`. The
original generated masters remain editable. To prepare their smaller PNGs and
embedded headers (requires Pillow):

```sh
python3 scripts/prepare-salting-house-sprite.py
python3 scripts/prepare-salt-assets.py
./scripts/build-dev-macos.sh
```

The binary embeds the custom PNGs. Neither the original `.e` packs nor save
formats need changes. `./tests/food-spoilage.sh` checks loading at every zoom,
inventory changes, fish and meat recipes, full output, staffing, shutdown,
animation phases, warehouse quantities, eight cart directions, alpha blending
and renderer state. Its PNG review is written to `.build/salt-sprite-review/`.
