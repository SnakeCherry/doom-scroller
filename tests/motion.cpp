#include "Backend/Scroll/Motion.hpp"

int main() {
    if (wheelLines(0, 200) || wheelLines(-9, 200) || wheelLines(3, 50)) return 1;
    if (wheelLines(10, 200) != -1 || wheelLines(-10, 200) != 1) return 2;
    if (wheelLines(20, 400) != -1 || wheelLines(-20, 200) != 2) return 3;
    if (wheelLines(100, 100) != -3 || wheelLines(20, 0)) return 4;

    for (int sign : {-1, 1}) {
        WheelMotion motion;
        auto move = [&](float y, double t) { return motion.update(sign * y, 200, t); };
        if (move(20, 0) != -2 * sign || move(12, .1) != -sign) return 5;
        // A brief crossing and overshoot must not generate reverse scrolling.
        if (move(2, .2) || move(-15, .3) || move(-20, .6)) return 6;
        if (move(0, .7) || move(1, .8) || !motion.waitingForNeutral()) return 7;
        if (move(0, .95) || motion.waitingForNeutral()) return 8;
        if (move(-12, 1.0) != sign) return 9;
        // Also handle a fast reversal with no sampled centre frame.
        if (move(20, 1.1) || !motion.waitingForNeutral()) return 10;
        if (move(0, 1.2) || move(0, 2.0) || !motion.waitingForNeutral()) return 11;
    }
}
