#!/bin/bash

set -e

PROJECT_ROOT="$(cd "$(dirname "$0")" && pwd)"
case "${1:-}" in
    "") BUILD_DIR="$PROJECT_ROOT/build"; GUI=ON ;;
    --core) BUILD_DIR="$PROJECT_ROOT/build-core"; GUI=OFF ;;
    *) echo "Usage: ./test.sh [--core]" >&2; exit 2 ;;
esac

cmake \
    -S "$PROJECT_ROOT" \
    -B "$BUILD_DIR" \
    -DBUILD_TESTING=ON -DPATHLAB_BUILD_GUI="$GUI" -DCMAKE_BUILD_TYPE=Debug

cmake --build "$BUILD_DIR"

ctest \
    --test-dir "$BUILD_DIR" \
    --output-on-failure
