#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
if [[ ! -x out/build/EYE-feed || ! -s models/face_detection_yunet_2023mar.onnx ]]; then
    echo "Install YuNet and run ./head-feeds/build.sh first. See README.md." >&2
    exit 1
fi
open -a "Brave Browser" "https://www.instagram.com/reels/"
exec ./out/build/EYE-feed --watch
