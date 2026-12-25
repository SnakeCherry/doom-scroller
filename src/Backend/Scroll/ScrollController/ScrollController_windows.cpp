#include "Backend/Scroll/ScrollController.h"

#define NOMINMAX
/** https://stackoverflow.com/questions/61921246/is-include-windows-h-bad-practice **/
#include <Windows.h>

void simulateScroll(int dY) {
    int noOfLines = dY/8;
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_WHEEL;
    input.mi.mouseData = noOfLines * WHEEL_DELTA;

    SendInput(1, &input, sizeof(INPUT));
}
