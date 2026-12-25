#include "Backend/Logger/logger.hpp"
#include "Backend/Scroll/ScrollController.h"
#import <ApplicationServices/ApplicationServices.h>
#define VERTICAL_ONLY 1

extern Logger logger;

void simulateScroll(int noOfLines) {
    CGEventRef scroll = CGEventCreateScrollWheelEvent(
        NULL, kCGScrollEventUnitLine, VERTICAL_ONLY,
        noOfLines); // Scroll up dY lines

    if (scroll == NULL) {
        logger.log(WARNING, "Scroll Event could not be created");
        return;
    }
    // Posts the scroll event to the current user session.
    // kCGSessionEventTap injects the event at the session level,
    // while kCGHIDEventTap injects it at a lower, HID-level stage
    // of the event system.
    // ALTERNATIVE: CGEventPost(kCGHIDEventTap, scroll);
    CGEventPost(kCGSessionEventTap, scroll);
    CFRelease(scroll);
    logger.log(INFO, "Scroll Event for Mac released");
}
