# Apple Silicon development

Run from the root of your checkout on the development branch.

```sh
./scripts/build-dev-macos.sh --run
```

Quit eZeus Dev before relaunching to see changes. Omit `--run` to build and install only.
The script compiles the current working tree, including uncommitted edits. Add new
source files to `eZeus.pro`. The first build takes several minutes. Later builds
reuse objects in `.build/arm64`.

## Local prerequisites

Use Xcode and native Homebrew under `/opt/homebrew`.

```sh
brew install qtbase sdl2-compat sdl3 sdl2_image sdl2_mixer sdl2_ttf dylibbundler
```

The first install expects a working English Zeus + Poseidon installation in
`~/Games/Zeus and Poseidon/app`, with the unpacked eZeus runtime, textures
and both XML files under `app/eZeus`. Keep these files outside Git.
On APFS the script clones the required data once. Changes to either installation
then stay local to that copy.

| Purpose | Location |
| --- | --- |
| Stable launcher | `~/Applications/eZeus.app` |
| Development launcher | `~/Applications/eZeus Dev.app` |
| Development data | `~/Games/eZeus Dev/` |
| Development saves | `~/Games/eZeus Dev/eZeus/Save/` |
| Launch log | `~/Games/eZeus Dev/eZeus/launch.log` |

The development launcher labels the game window **eZeus Dev**. Rebuilds can
replace the entire development `eZeus/Bin` folder. Keep custom content outside
that folder. Settings and saves start fresh and persist across builds.

## Git workflow

Keep `main` aligned with the upstream release you use as a baseline. Start
experiments from `development`. For example, to isolate a UI change, run

```sh
git switch development
git switch -c feature/ui
```

Review `git diff`, stage the intended source files, commit and push with
`git push -u origin HEAD`. Open a pull request targeting the fork's
`development` branch. Use `git fetch upstream` to check for original project
updates and review them before merging.

## Engine reference

Use the [engine map](docs/ENGINE.md) to trace a feature or the [balance settings index](docs/SETTINGS.md) to find a tunable value and its C++ callers.

## Mod Settings

Open **Mod Settings** on the main menu to edit global values. During a city game,
press **Esc → Mod Settings** to edit the active file. If the adventure already
has a local numbers.txt, this edits that adventure. Otherwise it edits global
values for all adventures without overrides. Hover over the scope label for the path.

- Type to search, or click Search first when editing a value. Use the wheel or
  Prev and Next to page through results. Hover over a name for its configuration key.
- Click a value and type to replace it. Backspace removes one digit. Enter finishes
  editing. Esc cancels the current edit. Right-click a value to undo its pending edit.
- **Edits** filters to pending changes. **Reset** stages the compiled default for
  one row. **Reset all** requires a second click and includes hidden rows.
- **Apply** saves all valid edits and reloads the file. **Close** discards pending
  changes. Values cached by existing units or buildings may only change when new
  objects are created. A valid range does not guarantee balanced gameplay.

Run `./tests/mod-settings.sh` to test the loader and writer against disposable
files. The partial adventure test intentionally exercises missing-key defaults.
