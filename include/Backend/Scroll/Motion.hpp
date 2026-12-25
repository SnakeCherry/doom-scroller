#pragma once
#include <algorithm>
#include <cmath>

// Image Y increases downwards. Positive wheel lines scroll up.
inline int wheelLines(float deltaY, float faceHeight) {
    if (!std::isfinite(deltaY) || !std::isfinite(faceHeight) || faceHeight <= 0) return 0;
    const float step = std::max(4.f, faceHeight * .05f);
    const int lines = static_cast<int>(std::min(3.f, std::abs(deltaY) / step));
    return deltaY > 0 ? -lines : lines;
}
