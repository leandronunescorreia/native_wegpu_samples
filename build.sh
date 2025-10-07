#!/bin/bash
set -e

CMD=${1:-build}
BUILD_DIR=build

if [ "$CMD" = "build" ]; then
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    emcmake cmake ..
    make
    echo "Build complete."
elif [ "$CMD" = "clear" ]; then
    rm -rf "$BUILD_DIR"
    echo "Build directory cleared."
else
    echo "Usage: $0 [build|clear]"
    exit 1
fi
