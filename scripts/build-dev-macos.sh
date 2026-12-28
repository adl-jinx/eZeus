#!/bin/bash
# Build the working tree and install only into the development sandbox.
set -euo pipefail
cd "$(dirname "$0")/.."
root=$PWD
build="$root/.build/arm64"
stable="$HOME/Games/Zeus and Poseidon/app"
dev="$HOME/Games/eZeus Dev"
app="$HOME/Applications/eZeus Dev.app"
[[ $(uname -m) == arm64 ]] || { echo "Run on Apple Silicon."; exit 1; }
export PATH="/opt/homebrew/opt/qtbase/bin:/opt/homebrew/bin:$PATH"
mkdir -p "$build"
(
    cd "$build"
    qmake QMAKE_APPLE_DEVICE_ARCHS=arm64 "$root/eZeus.pro"
    make -j"$(sysctl -n hw.ncpu)"
)
if [[ ! -e "$dev" ]]; then
    # APFS clones keep subsequent edits isolated, including custom adventures.
    stage=$(mktemp -d "$HOME/Games/.ezeus-dev.XXXXXX")
    mkdir -p "$stage/eZeus/Save" "$stage/Save"
    cp -cR "$stable"/{Adventures,Audio,Binks,DATA,Model} "$stage/"
    cp -cR "$stable/eZeus"/{Adventures,Fonts,Sanctuaries,Text,Zeus_MM.xml,Zeus_Text.xml,*.e} "$stage/eZeus/"
    touch "$stage/.dev-install"
    mv "$stage" "$dev"
fi
[[ -f "$dev/.dev-install" && ! -L "$dev" && ! -L "$dev/eZeus" ]] || {
    echo "Unexpected development folder. Check $dev"; exit 1;
}
bin="$dev/eZeus/Bin"
if [[ ! -x "$bin/eZeus" || "$build/eZeus" -nt "$bin/eZeus" || ! -f "$bin/libs/libSDL3.dylib" ]]; then
    stage=$(mktemp -d "$dev/eZeus/.bin.XXXXXX")
    (
        cd "$stage"
        mkdir libs
        cp "$build/eZeus" .
        dylibbundler -of -cd -b -x eZeus -d libs -p '@executable_path/libs/'
        # SDL2 compatibility loads SDL3 dynamically, outside the link graph.
        cp -L /opt/homebrew/lib/libSDL3.dylib libs/
        for file in eZeus libs/*.dylib; do codesign --verify --strict "$file"; done
    )
    if [[ -d "$bin" ]]; then
        previous=$(mktemp -d "$dev/eZeus/.previous.XXXXXX")
        mv "$bin" "$previous/"
        mv "$stage" "$bin" || { mv "$previous/Bin" "$bin"; exit 1; }
        rm -rf "$previous"
    else
        mv "$stage" "$bin"
    fi
fi
if [[ ! -e "$app" ]]; then
    mkdir -p "$HOME/Applications"
    launcher=$(mktemp -d "$HOME/Applications/.ezeus-launcher.XXXXXX")
    bundle="$launcher/eZeus Dev.app"
    mkdir -p "$bundle/Contents/MacOS"
    cp scripts/dev-info.plist "$bundle/Contents/Info.plist"
    clang scripts/dev-launcher.c -o "$bundle/Contents/MacOS/eZeusDev"
    codesign -s - "$bundle"
    mv "$bundle" "$app"
    rmdir "$launcher"
fi
codesign --verify --strict "$app"
echo "Ready at $app"
if [[ ${1:-} == --run ]]; then open "$app"; fi
