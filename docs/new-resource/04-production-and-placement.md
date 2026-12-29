# Step 04 — Add a producer and connect placement

[Previous](03-inventories-and-saves.md) · [Index](README.md) · [Next](05-sprites-and-overlays.md)

Skip new building construction when an existing producer already supplies the
new resource, but still review its inventory, output, sprites and save behavior.

## Production examples

[Salt Works](../../buildings/esaltworks.cpp) extends `eResourceBuildingBase`.
That base owns its output stock and common delivery cart. Salt Works accumulates
fractional production using the selected rate, staffing effectiveness and the
configured length of a game day. It preserves fractional progress in saves.

[Salted House](../../buildings/esaltinghouse.cpp) extends `eEmployingBuilding`.
Its `mStock` holds ingredients and products. `cartTasks()` offers input pickup
and output delivery. Supply and delivery carts have separate support directions.
The destructor removes those carts. `processingResource()` chooses a recipe,
`working()` checks its preconditions, and `timeChanged()` consumes and produces
stock through the inventory APIs.

For the proposed wood-to-charcoal processor, inspect
[eProcessingBuilding](../../buildings/eprocessingbuilding.cpp) before building a
second multiple input stock implementation. Its existing single input pattern may
already fit the contract.

## Use one predicate for work

Define when production is permitted, then use that condition for both simulation
and worker animation. The current salt buildings check enabled state, feature
settings, staffing and capacity; Salted House also checks ingredients and room
for its full output batch.

Do not derive working state from the presence of a worker sprite or resource
pile. Keep stored goods visible when the building is shut down. Separate numeric
production progress from render-frame animation.

## Registration map

| Concern | Files to inspect | Salt example |
|---|---|---|
| Type, base behavior, name, information | [ebuilding.h](../../buildings/ebuilding.h), [ebuilding.cpp](../../buildings/ebuilding.cpp) | New ID, readable title, stored salt and road/workforce explanation |
| Shared class include | [allbuildings.h](../../buildings/allbuildings.h) | Include the new producer where factories use it |
| Eligibility and campaign transitions | [eavailablebuildings.h](../../buildings/eavailablebuildings.h), [implementation](../../buildings/eavailablebuildings.cpp) | Availability, editable flags and `startEpisode` behavior |
| Base construction cost | [edifficulty.cpp](../../engine/edifficulty.cpp) | Cost is scaled through the normal difficulty calculation |
| Labor sector and industry mapping | [eemploymentdistributor.cpp](../../engine/eemploymentdistributor.cpp) | Salt production belongs to industry; map resource to producer where relevant |
| City and board registration | [eboardcity.cpp](../../engine/eboardcity.cpp), [egameboard.cpp](../../engine/egameboard.cpp) | Resource-building lists, timed updates and removal |
| Worker snapshot | [ethreadbuilding.cpp](../../engine/thread/ethreadbuilding.cpp) | Output and input-space visibility to carts |
| Build lists | [eZeus.pro](../../eZeus.pro), [CMakeLists.txt](../../CMakeLists.txt) | Add translation units and the required headers |

Search the reference type, then classify each match. For example,
`rg -n 'saltWorks|saltingHouse' buildings engine widgets fileIO` reveals the
current integration. A match involving a fishery-specific cast is not a suitable
place to insert an unrelated producer.

## Placement and preview

Add the construction mode and its type mapping, then update both
[placement](../../widgets/egamewidgetbuild.cpp) and
[preview](../../widgets/egamewidgetpaint.cpp). The preview must use the final
footprint and validation rules. Salt Works reuses fishery shoreline checks;
Salted House uses ordinary two-by-two construction.

In special placement paths, inspect center tile, tile rectangle, every tile's
under-building reference, ownership, orientation and payment. Generic board
construction handles many of these details. Duplicating only a sprite-producing
factory leaves out important state.

Register reconstruction in [ebuildingreader.cpp](../../fileIO/ebuildingreader.cpp)
and writer dispatch in [ebuildingwriter.cpp](../../fileIO/ebuildingwriter.cpp).
Keep orientation or other constructor arguments in the same order expected by
the reader before the common serialized building state.

## Completion check

The producer receives employees, advances through the board's simulation, stops
at full capacity or shutdown, can ship output and survives reconstruction.
Demolition clears its registrations and carts. Placement, preview and payment
agree for every supported orientation.
