# Step 01 — Define the resource contract

[Previous](00-agent-handoff.md) · [Index](README.md) · [Next](02-identity-and-categories.md)

A commodity needs a definition across production, storage, transport, consumption,
art and saves. Write down these decisions before changing the enum.

| Decision | Salt example | Preserved-food example |
|---|---|---|
| Internal ID | `salt` | `saltedFish`, `saltedMeat` |
| UI name | Salt | Salted fish, Salted meat |
| Category | Durable material | Food with unlimited lifetime |
| Storage | Warehouse | Granary |
| Producer | `eSaltWorks` | `eSaltingHouse`, displayed as Salted House |
| Inputs | No delivered ingredient | 4 fish or meat and 1 salt |
| Output | Default 2 per 30 game days | 4 units per default 15-day cycle |
| Staff | Default 12 | Default 12 |
| Base price of building | Default 80 drachmas | Default 120 drachmas |
| Footprint and placement | 2×2, fishery shoreline checks | 2×2, ordinary land placement |
| Transport load | 4 | 4 |
| Consumers | Salted House | Ordinary food vendors and households |
| Spoilage | None | None |

The quantities are gameplay units. Inventory art uses tiers, so four visible
sacks do not necessarily mean four stock units. Define that mapping explicitly.

## Choose the closest implementation

- Use [eResourceBuildingBase](../../buildings/eresourcebuildingbase.cpp) for a
  producer with one output and a common delivery cart.
- Use [eProcessingBuilding](../../buildings/eprocessingbuilding.cpp) for its
  existing single input processing pattern. [Olive press](../../buildings/eolivepress.cpp)
  demonstrates how little code is needed when that pattern fits.
- Use [eSaltingHouse](../../buildings/esaltinghouse.cpp) when there are multiple
  inputs/products, shared output capacity, and distinct supply and delivery carts.
- Refer to [fishery placement](../../widgets/egamewidgetbuild.cpp) for shoreline
  rules. A new shoreline producer still needs its own production behavior.

For recipes, also specify shortages, full output, partial batches, shutdown,
alternative recipes, work already completed, and whether ingredients can expire
before processing finishes. Salted House alternates when both recipes qualify.

## Proposed example

Suppose the next resource is **charcoal**, a durable material made from wood.
A possible contract is a 2×2 land-based kiln, warehouse storage, four units per
cart, no food consumption and no spoilage. Its recipe, cost and timing remain
design choices. Follow a processor for production and salt for category/storage
integration. Do not implement fishing, household food, or freshness behavior
simply because the salt references also contain those systems.

## Completion check

The brief identifies every producer, storage destination, consumer and visual
context. Optional trade support and new campaign/editor controls have an explicit
scope. Record chosen defaults so later agents can distinguish design decisions
from technical requirements.
