# Step 03 — Connect inventories, transport and saves

[Previous](02-identity-and-categories.md) · [Index](README.md) · [Next](04-production-and-placement.md)

## Inventory contract

Buildings expose `add`, `take`, `count`, `spaceLeft` and `cartTasks` through
[eBuildingWithResource](../../buildings/ebuildingwithresource.h). The amount
returned by an operation must agree with the physical inventory change.
Inspect [storage](../../buildings/estoragebuilding.cpp),
[producer stock](../../buildings/eresourcebuildingbase.cpp), and
[cart transfers](../../characters/ecarttransporter.cpp).

For a multiple input processor, distinguish total inventory from stock available to
other buildings. Salted House uses exact resource queries for raw ingredients,
but `count(food)` exposes finished food. Its `exportStock()` removes raw inputs
from the transferable age ledger. Without that distinction, a food vendor can
collect ingredients that should have been processed.

## Pathfinding sees a snapshot

[ethreadbuilding.cpp](../../engine/thread/ethreadbuilding.cpp) provides the data
used by asynchronous cart searches. Updating the live building alone leaves
those searches unaware of its resource or available space.

- Salt Works joins the existing `eResourceBuildingBase` snapshot branch.
- Salted House has a dedicated branch. It exposes two finished products and the
  remaining input space for salt, fish and meat.
- `resourceCount`, `resourceHas` and `resourceSpaceLeft` must describe the same
  public inventory contract as the live building.

Follow [cart decisions](../../characters/actions/ecarttransporteraction.cpp)
from task selection to pickup and delivery. A resource name or sprite cannot
establish that a path exists. Check road connection, destination acceptance,
capacity, task direction and the cart's supported-resource mask independently.

## Age and consumption

[eFoodStock](../../engine/efoodstock.cpp) stores resource, quantity and elapsed
days in batches. Physical quantities remain in the owner. Food aging removes
expired quantities through the owner's stock APIs.

- A perishable addition needs a lifetime mapping and matching `mFood` accounting
  at production, intake, withdrawal, processing and disposal.
- A durable material such as salt can remain untracked by the food ledger.
- Permanently preserved food still needs a tracked identity with lifetime zero.
  Generic food carts and vendors use the ledger to retain the actual food type.
- Transfers retain age. Copying physical counts while resetting their batch ages
  changes spoilage behavior. Use the existing transfer helpers.
- Household delivery uses scaled food portions. See
  [vendor consumption](../../buildings/evendor.cpp) and
  [agora distribution](../../buildings/eagorabase.cpp).

## Save layout and migration

Read [efileformat.h](../../fileIO/efileformat.h) before changing serialized data.
Current additions have named `foodStock`, `saltWorks` and `saltingHouse` versions.
Add a version for the next layout change and keep read/write order symmetric.

A particularly important example is the **price maps**. The campaign and board
write values in map order without writing a resource key for every entry. Adding
a default price changes the number of values expected by the reader. Both
[ecampaign.cpp](../../engine/ecampaign.cpp) and
[egameboardread.cpp](../../engine/egameboardread.cpp) skip new entries when reading
older streams. Copy that migration pattern for a new commodity.

Also inspect these independent migration points.

| Saved data | Reference and required decision |
|---|---|
| Storage acceptance, overflow and limits | [estoragebuilding.cpp](../../buildings/estoragebuilding.cpp), [base stash](../../buildings/ebuildingwithresource.cpp). Give new relevant goods a limit/acceptance policy and retain explicit existing choices. |
| Cart support and generic food IDs | [ecarttransporter.cpp](../../characters/ecarttransporter.cpp). Old aggregate masks can exclude new goods. |
| Pending cart tasks | [ecarttransporteraction.cpp](../../characters/actions/ecarttransporteraction.cpp). A task can retain an old composite resource value. |
| Building availability flags | [eavailablebuildings.cpp](../../buildings/eavailablebuildings.cpp). Guard added fields and provide a default for old campaigns. |
| Building creation and progress | [reader](../../fileIO/ebuildingreader.cpp), [writer](../../fileIO/ebuildingwriter.cpp), and the producer's `read`/`write`. Restore stock, progress, recipe selection and cart references. |

The historical generic food value was 255. Expanding the food mask required
explicit handling in old carts, tasks and batch ledgers. Apply such conversions
only where the saved value represents that resource/mask.

## Completion check

Plan checks for a partial delivery, a full destination, an old cart, an old
warehouse, overflow stock, a save mid-production and a save with cargo in transit.
Adding a resource bit without these migration decisions can appear to work in a
new city while failing in a loaded one.
