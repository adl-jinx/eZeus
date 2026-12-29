# Step 05 — Prepare sprites and resource layers

[Previous](04-production-and-placement.md) · [Index](README.md) · [Next](06-menus-and-settings.md)

Read [SPRITES.md](../SPRITES.md) for the current coordinates and salt artwork.
This step describes the workflow to repeat for a new commodity.

## Separate the visual contexts

| Context | Current example | Integration point |
|---|---|---|
| Empty building | Salted House `empty-master.png`; Salt Works master | `getTexture`, building texture loader |
| Resource unit | Salt sack master | Resource helper `icon` |
| Stored warehouse bay | Empty original bay plus one to four sacks | `eWarehouseBase::getSpaceOverlays` |
| Cargo in transit | Original empty cart plus salt at each direction/load tier | `eCartTransporter::getSecondaryTexture` |
| Ingredients and finished goods at producer | Separate count-dependent stock canvases | Producer `getOverlays` |
| Working person | Four worker poses on a common baseline | `working()` and animation-frame selection |

The local implementation uses a custom embedded base for Salted House and a
custom open salt sack. Earlier procedural bases or wool cargo placeholders do
not describe the current working tree. Preserved fish and meat reuse the food
art with color tints. Use separate cached compositions so raw goods keep their
original colors.

## Find references in the original packs

[export-resource-sprites.py](../../scripts/export-resource-sprites.py) exports
named icons, warehouse quantities and cart loads from installed local packs.
Its defaults point to the Dev runtime and a sibling `eZeus-extracted-assets`
folder; `--game-data` and `--output` override those locations. It requires Pillow.
The generated resource manifest records atlas/frame provenance.

For example, the original wine resource uses `stor_bays` frames 62–65, an
`interface_stor_bays` icon at frame 134 and cart frames starting at 8716. The
winery building is a separate reference. Original exported game artwork stays
local. The local browser and pack availability must be recreated on another Mac.

## Keep masters and generate variants

The active asset pipeline keeps custom source PNGs and prompts under `assets/`.

| Input | Generator | Output |
|---|---|---|
| `assets/buildings/salting-house/empty-master.png` | [prepare-salting-house-sprite.py](../../scripts/prepare-salting-house-sprite.py) | Four PNG sizes and [saltingHouseImages.h](../../spriteData/saltingHouseImages.h) |
| Salt resource, works and worker masters under `assets/` | [prepare-salt-assets.py](../../scripts/prepare-salt-assets.py) | Sack/icon/base/pose variants and [saltImages.h](../../spriteData/saltImages.h) |

Use tile heights 15, 30, 45 and 60. At 30, Salted House uses a 118×94 canvas,
Salt Works 118×100. Keep a consistent bottom anchor. Crop the resource to its
visible alpha bounds so isolated faint pixels cannot make it appear tiny.
Crop worker poses with a shared box and baseline to avoid animation jitter.

Generated headers contain PNG bytes. Change masters or preparation logic, then
regenerate. Hand-editing the byte arrays loses reproducibility. Record new
Python dependencies explicitly. Do not regenerate existing assets for an
unrelated documentation or gameplay-only change.

## Load and compose

[ebuildingtextures](../../textures/ebuildingtextures.cpp) loads the embedded
Salted House base; [egametextures](../../textures/egametextures.cpp) dispatches
its lazy loader. Register new files in both build systems.

[eSaltTextures](../../textures/esalttextures.cpp) decodes and composes salt
layers. The current cache belongs to `eBuildingTextures`, keeping it associated
with the renderer and zoom. `eBinaryImageLoader::loadSurface` reads original
atlas data for the reused empty bays, carts and food units.

Important composition details from this implementation apply to future assets.

- An empty base permits stock to disappear when consumed or spoiled.
- `getOverlays()` must remain enabled for idle stock; gate only the worker on
  `working()`. Salted House draws food, then worker, then foreground sacks.
- `eOverlay` positions normally use isometric tile coordinates. A full-size
  transparent canvas at `{0, 0, texture, true}` lets layer preparation use pixels
  relative to the base instead.
- Salt's warehouse canvas is 58×50 at the 30 zoom. The original 58×36 floor is
  moved down 14 pixels to preserve the bottom anchor. Keeping only the sacks
  would remove the bay floor.
- Carts need all eight orientations and the chosen load tiers, including mirrored
  atlas regions and inherited offsets. A static side-on sack is insufficient.
- Preserve RGBA alpha. The current surface compositor corrects translucent edge
  colors before upload. Do not disturb live renderer clip, viewport, scale,
  target or color state while generating a layer.
- The current worker uses `(textureTime()/6)%4`. This follows render frames and
  can animate during a simulation pause. Use a simulation clock if a future
  design requires work animation to freeze with the game.

## Completion check

There is a documented source for every image, a repeatable generator, all zoom
variants, proper alpha and anchors, count-dependent layers, and a cache owned
by the appropriate renderer. Review empty/full/idle states separately from art
quality. Refer to the next verification step for the visual checks.
