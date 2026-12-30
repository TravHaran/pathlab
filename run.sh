#!/bin/bash
set -euo pipefail

root="$(cd "$(dirname "$0")" && pwd)"
build="$root/build-release"
target="${1:-pathlab}"

case "$target" in
    pathlab|demo_1[abc]|demo_2[abcd]) ;;
    *) echo "Usage: ./run.sh [pathlab|demo_1a..demo_1c|demo_2a..demo_2d]" >&2; exit 2 ;;
esac

cmake -S "$root" -B "$build" -DCMAKE_BUILD_TYPE=Release -DPATHLAB_BUILD_GUI=ON -DBUILD_TESTING=OFF
cmake --build "$build" --config Release --target "$target"

# The historical demos still read fonts relative to their working directory.
if grep -q '^CMAKE_CONFIGURATION_TYPES:' "$build/CMakeCache.txt"; then
    build="$build/Release"
fi
cd "$build"
exec "./$target"
