#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
cmake -S . -B out/build "$@"
cmake --build out/build --target EYE-feed --parallel
./out/build/EYE-feed --test
