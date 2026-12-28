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
