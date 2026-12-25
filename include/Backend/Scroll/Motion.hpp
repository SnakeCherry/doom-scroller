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

// Keep scrolling while held. Once the movement ends, ignore overshoot in
// either direction until the user has paused inside the neutral zone.
class WheelMotion {
public:
    int update(float deltaY, float faceHeight, double seconds) {
        if (!std::isfinite(deltaY) || !std::isfinite(faceHeight) || faceHeight <= 0) {
            neutralSince_ = -1;
            return 0;
        }
        const int lines = wheelLines(deltaY, faceHeight);
        const int direction = (lines > 0) - (lines < 0);
        if (active_ && direction != active_) {
            active_ = 0;
            waiting_ = true;
        }
        if (waiting_) {
            if (direction) {
                neutralSince_ = -1;
            } else if (neutralSince_ < 0 || seconds - lastNeutral_ > 0.5) {
                neutralSince_ = seconds;
            } else if (seconds - neutralSince_ >= 0.2) {
                waiting_ = false;
                neutralSince_ = -1;
            }
            lastNeutral_ = seconds;
            return 0;
        }
        active_ = direction;
        return lines;
    }

    bool waitingForNeutral() const { return waiting_; }

private:
    int active_ = 0;
    bool waiting_ = false;
    double neutralSince_ = -1;
    double lastNeutral_ = -1;
};
