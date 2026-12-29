# Add a resource to eZeus

Use this series when adding a commodity, its producer, its transport and its art.
Start here when handing the repository to an agent with no conversation history.
Each step states what to decide, which code to inspect, and what must be true
before moving on. Follow the links into the working tree for exact implementations.

## Read in order

| Step | Document | Result |
|---|---|---|
| 00 | [Agent handoff](00-agent-handoff.md) | A reusable task brief and repository orientation |
| 01 | [Define the resource](01-define-the-resource.md) | A design contract and a list of systems affected |
| 02 | [Assign identity and categories](02-identity-and-categories.md) | Stable IDs, names, prices, masks and city counters |
| 03 | [Connect inventories and saves](03-inventories-and-saves.md) | Transportable stock with migration for old saves |
| 04 | [Add production and placement](04-production-and-placement.md) | A staffed building, recipes, carts and construction |
| 05 | [Prepare sprites and overlays](05-sprites-and-overlays.md) | Base art, inventory layers, icons, warehouse and cart visuals |
| 06 | [Wire menus and settings](06-menus-and-settings.md) | Player controls, status text and tunable values |
| 07 | [Verify and hand over](07-verification-and-handover.md) | Evidence, troubleshooting and a delivery checklist |

## References used by this series

The examples follow the code based on commit `55ac7117` plus the local artwork
and overlay changes present when this guide was written. Those local changes
include new files that may not yet be committed. Check `git status` before work.
The guide does not establish that the current working tree passed runtime tests.

- **Salt** is a durable commodity produced by coastal Salt Works and held in warehouses.
- **Salted fish and salted meat** are permanently preserved foods held in granaries.
- **Salted House** is the current player-visible name. Its C++ class remains
  `eSaltingHouse`, its building ID is `saltingHouse`, and its asset folder is
  `assets/buildings/salting-house/`.
- **Charcoal** in the steps is a proposed example to illustrate the workflow.
  It is not implemented, and its suggested ID must be rechecked before use.

The existing [building/resource overview](../ADDING_BUILDINGS_AND_RESOURCES.md)
provides a compact cross-reference. [SPRITES.md](../SPRITES.md) describes the
current artwork in detail. [ENGINE.md](../ENGINE.md) maps the broader engine.
[DEVELOPMENT.md](../../DEVELOPMENT.md) explains the installed Dev environment.
[SETTINGS.md](../SETTINGS.md) lists the numeric configuration declarations.

## Where changes take effect

C++ and embedded PNG changes require rebuilding and restarting the executable.
Mod Settings reloads exposed numeric values during play. A value copied into a
building at construction, such as its workforce capacity, can still require a
new building. The Dev installation is separate from the source checkout.
Editing an exported reference image does not update an embedded sprite.
