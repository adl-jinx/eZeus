#!/bin/bash
# Apple Silicon integration test. Reuse qmake objects and local game data.
set -euo pipefail
cd "$(dirname "$0")/.."
root=$PWD
game="$HOME/Games/eZeus Dev"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/eZeus/Bin"
ln -s "$game/DATA" "$tmp/DATA"
for file in Fonts interface.e i15.e i30.e; do
    ln -s "$game/eZeus/$file" "$tmp/eZeus/$file"
done
# Use a hidden software surface so no game window or audio device is needed.
sed 's/SDL_WINDOW_SHOWN/SDL_WINDOW_HIDDEN/;s/SDL_RENDERER_ACCELERATED/SDL_RENDERER_SOFTWARE/' emainwindow.cpp > "$tmp/window.cpp"
cat > "$tmp/check.cpp" <<'CPP'
#define main gameEntry
#include "main.cpp"
#undef main
#include <cassert>
void testFoodSpoilage();
void testSaltOverlays();
int main() {
    assert(init());
    eGameDir::initialize();
    eNumbers::sLoad();
    eSettings settings;
    settings.fMediumTextures = settings.fLargeTextures = false;
    eMainWindow window;
    assert(window.initialize(settings));
    assert(eGameTextures::initialize(window.renderer()));
    std::string text;
    while(!eGameTextures::loadNextMenu(settings, text)) {}
    while(!eGameTextures::loadNextGame(settings, text)) {}
    testSaltOverlays();
    testFoodSpoilage();
}
CPP
cd .build/arm64
qmake QMAKE_APPLE_DEVICE_ARCHS=arm64 "$root/eZeus.pro"
make -j"$(sysctl -n hw.ncpu)"
objects=()
for file in *.o; do
    case "$file" in main.o|emainwindow.o) continue;; esac
    objects+=("$file")
done
clang++ -std=c++17 -I"$root" -I/opt/homebrew/include -I/opt/homebrew/include/SDL2 \
    "$tmp/check.cpp" "$tmp/window.cpp" "$root/tests/food-spoilage.cc" "$root/tests/salt-overlays.cc" "${objects[@]}" \
    -L/opt/homebrew/lib -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf -o "$tmp/eZeus/Bin/check"
cd "$tmp"
EZEUS_SPRITE_REVIEW_DIR="$root/.build/salt-sprite-review" SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy DYLD_LIBRARY_PATH=/opt/homebrew/lib ./eZeus/Bin/check
echo "Food spoilage and salt overlay tests passed."
