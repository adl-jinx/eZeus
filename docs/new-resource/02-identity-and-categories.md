# Step 02 — Assign identity and categories

[Previous](01-define-the-resource.md) · [Index](README.md) · [Next](03-inventories-and-saves.md)

## Resource bits and masks

[eresourcetype.h](../../engine/eresourcetype.h) stores resources as bit flags.
Individual IDs and aggregate masks serve different purposes. Preserve existing
bit positions because saves store these values.

The current additions use `salt = 1 << 24`, `saltedFish = 1 << 25` and
`saltedMeat = 1 << 26`. Bits 20–23 already represent horses, chariots, silver
and drachmas. Check the entire enum before assigning a new bit.

For the proposed charcoal example, bit 27 is unused in the documented working
tree. The following illustrates its placement, not a patch to apply blindly.

```cpp
// After saltedMeat and before aggregate masks.
charcoal = 1 << 27,
allBasic = ((1 << 20) - 1) | (7 << 24) | (1 << 27),
// Keep the current warehouse/trade expressions and other explicit IDs.
// Extend allTransportable where it is declared later in the enum.
allTransportable = ((1 << 22) - 1) | (7 << 24) | (1 << 27),
```

Charcoal would remain outside `food`. A new edible commodity must also join
`food`. The existing `warehouse` expression excludes foods except wheat, while
`tradePost` follows `allBasic`. Review the consequences of each mask change.
Use unsigned/wider storage only with a deliberate serialization migration if
the available signed integer bits become insufficient.

## Helper dispatch

Trace each new ID through [eresourcetype.cpp](../../engine/eresourcetype.cpp).

| Function | What to provide |
|---|---|
| `extractResourceTypes` | Include the individual resource when its bit is present |
| `typeName`, `typeLongName` | UI names or the chosen localization mechanism |
| `icon` | A real icon at each UI scale |
| `transportSize` | Cart capacity; salt and preserved food use four |
| `defaultPrice` | Initial value used by price maps |
| `isSingleType` | Existing bit-based behavior; preserve its assumptions |

Adding a bit to `allBasic` does not automatically add a row to a handwritten map.
Update [eBoardCity::mResources](../../engine/eboardcity.h) so stored stock appears
in city totals. Inspect waiting-stock accounting for goods on carts. Trace
[resource totals](../../engine/eboardcity.cpp) and
[board price initialization](../../engine/egameboard.cpp).

## Building identities

If a new producer is needed, append its serialized building ID in
[ebuilding.h](../../buildings/ebuilding.h). Add its construction mode in
[ebuildingmode.h](../../widgets/ebuildingmode.h) and map it in
[ebuildingmode.cpp](../../widgets/ebuildingmode.cpp).
The player-visible Salted House name intentionally differs from `saltingHouse`.
Document such differences rather than renaming saved IDs to match a label.

## Completion check

Enumerating the appropriate mask returns the commodity once. Its name, icon,
capacity and price resolve. Storage categories match the contract, city totals
can represent it, and every pre-existing ID retains its numeric value.
