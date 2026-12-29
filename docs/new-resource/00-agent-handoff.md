# Step 00 — Orient the next agent

[Series index](README.md) · [Next step](01-define-the-resource.md)

## Establish the actual starting state

1. Read applicable `AGENTS.md` instructions if present.
2. Run `git status -sb`, `git log -5 --oneline`, and inspect the existing diff.
   Identify the user's changes before editing. The resource and art examples may
   depend on uncommitted source, assets and generated headers.
3. Read this series, then the specific linked producer and texture implementation.
   Use `rg` to trace a reference resource through the current tree. Do not copy
   numeric IDs from documentation without checking their current assignments.
4. Check the requested execution scope. A documentation task needs no build or
   game launch. Asset preparation, builds, tests, installation and visual review
   are separate actions and should follow the user's instructions.

The project is C++17 with SDL rendering. The development build uses qmake on
Apple Silicon. Both qmake and CMake list translation units explicitly.

| Area | Entry point |
|---|---|
| Commodity identity | [eresourcetype.h](../../engine/eresourcetype.h), [helpers](../../engine/eresourcetype.cpp) |
| Producer | [Salt Works](../../buildings/esaltworks.cpp) |
| Multiple ingredients | [Salted House](../../buildings/esaltinghouse.cpp) |
| Cart decisions | [ecarttransporteraction.cpp](../../characters/actions/ecarttransporteraction.cpp) |
| Worker view of stock | [ethreadbuilding.cpp](../../engine/thread/ethreadbuilding.cpp) |
| Spoilage and age transfer | [efoodstock.cpp](../../engine/efoodstock.cpp), [cart transfers](../../characters/ecarttransporter.cpp) |
| Custom art composition | [esalttextures.cpp](../../textures/esalttextures.cpp) |
| Save versions | [efileformat.h](../../fileIO/efileformat.h) |

## Copyable task brief

Replace the bracketed fields before handing this to another agent.

```text
Work in the existing eZeus repository. Read docs/new-resource/README.md and
follow steps 00–07. Inspect git status and preserve my existing changes.

Add the resource [internal ID and player-visible name].
It is [food / durable material / perishable input].
Store it in [granary / warehouse / other].
Produce it using [existing building / new building and footprint].
Inputs and ratio are [recipe]. Production takes [game days] at full staffing.
It needs [workers] and costs [base cost]. Placement requires [terrain/road rule].
Shelf life is [days/months/unlimited]. Household consumption is [yes/no].
Trade and campaign availability should be [scope].

Use [reference resource] for inventory and transport behavior, and
[reference building] for placement and staffing.
Art should use [existing sprites with tint / new masters]. Implement an empty
base, stock layers and working-state animation where appropriate.

Execution permitted for this task is [code only / build / tests / install /
gameplay and visual review]. Follow this restriction even if a guide lists
additional checks. Record any checks you cannot perform.

Deliver source, assets/preparation steps, matching build lists, save migration,
documentation and a concise report. Include the exact steps I should use to
find and test the feature, and state what remains unverified.
```

If the brief leaves a material design choice open, record the choice in the
resource contract. Keep a request for a durable ingredient separate from a
request to add its future consumer building.
