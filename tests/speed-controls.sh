#!/bin/bash
# Apple Silicon UI test. Supply any compatible saved game to test migration.
set -euo pipefail
if [[ $# != 1 || ! -f "$1" ]]; then
    echo 'Usage: tests/speed-controls.sh /path/to/city.ez' >&2
    exit 1
fi
save=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
cd "$(dirname "$0")/.."
root=$PWD
game="$HOME/Games/eZeus Dev"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/eZeus/Bin"
ln -s "$game/DATA" "$tmp/DATA"
for file in Fonts Text interface.e i15.e i30.e Zeus_MM.xml Zeus_Text.xml; do
    ln -s "$game/eZeus/$file" "$tmp/eZeus/$file"
done
cp "$save" "$tmp/legacy.ez"
sed 's/SDL_WINDOW_SHOWN/SDL_WINDOW_HIDDEN/;s/SDL_RENDERER_ACCELERATED/SDL_RENDERER_SOFTWARE/' emainwindow.cpp > "$tmp/window.cpp"
cd .build/arm64
qmake QMAKE_APPLE_DEVICE_ARCHS=arm64 "$root/eZeus.pro"
make -j"$(sysctl -n hw.ncpu)"
objects=()
for file in *.o; do
    case "$file" in main.o|emainwindow.o) continue;; esac
    objects+=("$file")
done
clang++ -std=c++17 -I"$root" -I/opt/homebrew/include -I/opt/homebrew/include/SDL2 \
    "$root/tests/speed-controls.cc" "$tmp/window.cpp" "${objects[@]}" \
    -L/opt/homebrew/lib -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf -o "$tmp/eZeus/Bin/check"
cd "$tmp"
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy DYLD_LIBRARY_PATH=/opt/homebrew/lib
./eZeus/Bin/check 800 600
./eZeus/Bin/check 1920 1080
