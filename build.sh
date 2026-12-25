#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
cmake -S . -B out/build -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON "$@"
cmake --build out/build --parallel
