#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
for model in models/face_detection_yunet_2023mar.onnx models/webface_r50_pfc.onnx; do
    if [[ ! -s "$model" ]]; then
        echo "Missing $model. See README.md for setup." >&2
        exit 1
    fi
done
exec ./out/build/EYE
