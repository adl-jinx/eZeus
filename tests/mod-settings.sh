#!/bin/bash
# Exercise the real loader with disposable global and adventure files.
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
"${CXX:-c++}" -std=c++17 -I. tests/mod-settings.cc enumbers.cpp emodsettings.cpp eloadtexthelper.cpp -o "$tmp/check"
cd "$tmp"
./check > loader.log || { cat loader.log; exit 1; }
echo "Mod settings tests passed."
