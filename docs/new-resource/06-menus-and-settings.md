# Step 06 — Expose the feature to the player

[Previous](05-sprites-and-overlays.md) · [Index](README.md) · [Next](07-verification-and-handover.md)

## Construction and information

[egamemenu.cpp](../../widgets/egamemenu.cpp) contains the build choices. Salt
Works appears in the raw-material list and Salted House in the processing list.
Add the intended choice and check whether availability can hide it. Confirm the
public label against the internal mode/class name.

[ebuilding.cpp](../../buildings/ebuilding.cpp) supplies names and information.
Explain the actual recipe, workforce, road requirement, destination and current
state. Do not infer production from permanently painted piles. The salt buildings
now use count-dependent layers and share working predicates with production.

Inspect [storage controls](../../widgets/infowidgets/estorageinfowidget.cpp) when
adding a warehouse or food row. Labels, quantity counters, acceptance switches
and capacity controls need enough space. Existing table dimensions are fixed;
adding an enum can make controls overlap without a compiler error.

A preserved food also belongs in the granary freshness view. It should show
stable shelf life and zero projected losses. A perishable addition must use the
same batch information for its display and expiry calculations.

## Numeric configuration

The resource examples declare settings in [enumbers.h](../../enumbers.h) and
load them in [enumbers.cpp](../../enumbers.cpp). The loader also populates
[eModSettings](../../emodsettings.cpp), which supplies the existing panel.
Add a loader declaration rather than a second independent UI list.

An existing declaration illustrates the format.

```cpp
loadI("salt_works_units_per_month_i", sSaltWorksUnitsPerMonth, 2, 1, 100);
```

This binds a configuration key, backing variable, default and valid range. A
new charcoal rate would need its own variable declaration, definition, loader
entry and production-code use. Pick ranges based on the algorithm. Allowing zero
for a divisor requires handling that case explicitly.

Search **salt** in Mod Settings to inspect both example buildings' values.
The current working tree has 212 loader entries. Update the count assertion in
[mod-settings.cc](../../tests/mod-settings.cc) when intentionally adding entries.
Regenerate [SETTINGS.md](../SETTINGS.md) with
`python3 scripts/index-settings.py` after source changes.

Campaign-specific `numbers.txt` files can override the runtime's global file.
The panel shows the file being edited. Determine when a value is read. Rate
changes can apply on the next tick, while constructor-copied workforce capacity
may require a newly constructed building. Explain this to the player.

## Publication and trade scope

A default price and trade-post category make a commodity representable. Existing
campaign cities will not automatically gain new export/import routes. Check
[world-city rules](../../engine/eworldcity.cpp),
[trade posts](../../buildings/etradepost.cpp) and scenario/editor controls when
trade is in the requested scope. Similarly, a human build menu does not create
an AI plan for the new industry; inspect [engine/ai](../../engine/ai/) separately.

## Completion check

The player can find the producer, read its real requirements, control relevant
storage orders and edit its supported settings. Document intentional campaign,
AI, trade or localization limits instead of implying that resource registration
alone implements all of them.
