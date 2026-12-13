#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
if ! command -v cmake >/dev/null 2>&1; then
    echo 'CMake 3.20+ is required: https://cmake.org/download/' >&2
    exit 1
fi
if ! xcode-select -p >/dev/null 2>&1; then
    echo 'Install Command Line Tools: xcode-select --install' >&2
    exit 1
fi
arch="$(uname -m)"
build="build/macos-$arch"
cmake -S . -B "$build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="$arch"
cmake --build "$build" --config Release --parallel
printf '\nApplication: %s/LittleWorld.app\n' "$build"
