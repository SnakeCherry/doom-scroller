#include "Backend/Scroll/ScrollController.h"
#include "Backend/Logger/logger.hpp"
#include <X11/Xlib.h>
#include <X11/extensions/XTest.h>

extern Logger logger;

void simulateScroll(int dY) {
    Display* display = XOpenDisplay(NULL);
    if (!display) {
        logger.log(ERROR, "Unable to open display");
        return;
    }
    int button = (dY > 0) ? 4 : 5;
    int noOfLines = std::abs(dY/8);

    for (int i = 0; i < noOfLines; ++i) {
        XTestFakeButtonEvent(display, button, True, CurrentTime);
        XTestFakeButtonEvent(display, button, False, CurrentTime);
    }
    XFlush(display);
    XCloseDisplay(display);
}
