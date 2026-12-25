#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
models=(models/face_detection_yunet_2023mar.onnx)
case "${1:-}" in
    --feeds) command=(./out/build/EYE-feed --watch) ;;
    "") command=(./out/build/EYE); models+=(models/webface_r50_pfc.onnx) ;;
    *) echo "Usage: ./run.sh [--feeds]" >&2; exit 2 ;;
esac
if [[ ! -x "${command[0]}" ]]; then
    echo "Run ./build.sh first. Feed mode requires macOS." >&2
    exit 1
fi
for model in "${models[@]}"; do
    if [[ ! -s "$model" ]]; then
        echo "Missing $model. See README.md for setup." >&2
        exit 1
    fi
done
exec "${command[@]}"
