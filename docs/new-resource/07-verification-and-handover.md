# Step 07 — Verify and hand over

[Previous](06-menus-and-settings.md) · [Series index](README.md)

Use this checklist according to the user's authorized execution scope. This
guide lists available checks; it does not assert they ran or require a game
launch for a code only request.

## Build and installation

On the documented Apple Silicon setup, `./scripts/build-dev-macos.sh` compiles
and installs to the separate Dev runtime. Adding `--run` launches the Dev app.
Quit and restart the game to use a new C++ build or embedded PNG. Exposed Mod
Settings parameters can reload while playing, subject to constructor caching.

If artwork changed, run the relevant preparation script first. The exporter is
optional reference tooling and does not change installed packs or embedded art.
Read the commands in [the existing overview](../ADDING_BUILDINGS_AND_RESOURCES.md)
before selecting which ones apply.

## Verification matrix

| Area | Check |
|---|---|
| IDs and categories | New bit is unique; existing IDs unchanged; food/storage/transport masks match the design |
| Inventory | Accepted amounts, withdrawals and space agree; full storage cannot create or discard stock unexpectedly |
| Logistics | Producer ships; supply carts collect each ingredient; destination accepts it; road paths work; partial and failed deliveries retain cargo |
| Snapshots | Worker-thread counts and input space match the live building; raw ingredients remain private where intended |
| Production | No staff, partial staff, full staff, disabled feature, shutdown, shortages, full output, alternate recipes and partial progress |
| Food | Age survives transfers; oldest stock is withdrawn; preserved food stays stable; vendors and households can consume it |
| Saved state | Old save, old cart masks, old acceptance/limits, production fraction, recipe preference and cargo in transit |
| Runtime views | Menu, preview, placement, price, counters, information, settings and storage rows at small and large UI scales |
| Art | Four zooms, empty/full stock, idle worker, four poses, warehouse tiers, eight cart directions, alpha and renderer recreation |

The existing [food test](../../tests/food-spoilage.cc) includes batch, transfer,
preservation and embedded-building-texture assertions in the current local tree. The
[salt overlay test](../../tests/salt-overlays.cc) exercises the visual layers.
`./tests/food-spoilage.sh` builds a disposable SDL installation and calls both.
It also renders PNG reviews into `.build/salt-sprite-review/`, so it is not a
pure source only check. [mod-settings.sh](../../tests/mod-settings.sh) exercises
the numeric settings loader/writer in disposable files.

Extend assertions for a new resource's behavior instead of merely checking that
its enum or icon exists. Record the command, outcome and any skipped checks.
A clean compile establishes compilation; it cannot establish that a cart reaches
a real warehouse or that a sprite has a convincing footprint.

## Troubleshooting

| Symptom | Inspect first |
|---|---|
| Goods never leave the producer | Staff and actual quantity, outbound `cartTasks`, road connection, target capacity/acceptance, cart support mask, threaded snapshot |
| New city works, old city fails | Price-map read guards, saved acceptance/limits, cart/task masks, building availability migration |
| Vendor collects raw ingredients | Processor `count(food)`, `exportStock`, snapshot output list and pickup contract |
| Transfers make food fresh again | Batch-ledger copy/removal/replacement in cart helpers |
| Salt or food vanishes only visually | Physical `count` versus overlay count, stock tier, cached source and alpha bounds |
| Empty or shut-down building still has permanent stock | Stock painted into base, or worker/stock layers gated together |
| Cargo looks like the old placeholder | Current cart dispatch and `eSaltTextures::cart`; exported browser art does not update the executable |
| Black/fringed/shifted artwork | RGBA conversion, premultiplied versus straight alpha, floor/canvas bottom anchors, offsets and renderer state |
| Save parsing breaks after a new resource | Positional price loops grew; read/write fields or enum values moved; missing old-version skip |
| Resource exists but AI/trade ignores it | Industry/resource mappings, AI plans, city trade offers and scenario settings |

## Final handoff

- [ ] Source and both build lists include the new implementation.
- [ ] IDs, masks, defaults and migrations are documented.
- [ ] Masters, prompts, preparation scripts and generated custom headers agree.
- [ ] Original game packs, exported original art and personal saves stay local.
- [ ] Tests/checks and visual review outcomes are recorded accurately.
- [ ] Installation and restart requirements are stated.
- [ ] Known missing behavior is explicit, including AI/trade/localization scope.
- [ ] Only intended files are staged; the user's existing changes remain accounted for.
- [ ] The feature brief and documentation links work in the delivered checkout.

To hand over the next feature, use [the task template](00-agent-handoff.md).
Specify what is already implemented, what still needs work, and which execution
steps the next agent may perform. Include asset generators and local data paths
only where they are needed to reproduce the result.
