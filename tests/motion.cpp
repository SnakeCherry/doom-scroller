#include "Backend/Scroll/Motion.hpp"

int main() {
    if (wheelLines(0, 200) || wheelLines(-9, 200) || wheelLines(3, 50)) return 1;
    if (wheelLines(10, 200) != -1 || wheelLines(-10, 200) != 1) return 2;
    if (wheelLines(20, 400) != -1 || wheelLines(-20, 200) != 2) return 3;
    if (wheelLines(100, 100) != -3 || wheelLines(20, 0)) return 4;
}
