#include "Backend/Application.hpp"
#include "Backend/Logger/logger.hpp"

#include <iostream>
#ifdef __APPLE__
#include <ApplicationServices/ApplicationServices.h>
#endif

Logger logger;
int main() try {
#ifdef __APPLE__
    if (!CGPreflightPostEventAccess() && !CGRequestPostEventAccess()) {
        std::cerr << "Scrolling requires Accessibility access. In System Settings > "
                     "Privacy & Security > Accessibility, enable the launching app "
                     "or EYE, then quit and reopen it.\n";
        return 1;
    }
#endif
    std::cerr << "Wheel mode. Place the pointer over a scrollable page. "
                 "For Brave arrow keys use ./run.sh --feeds.\n";
    Application app;
    app.run();
    app.shutdown();
    return 0;
} catch (const std::exception& error) {
    std::cerr << "EYE failed: " << error.what() << '\n';
    return 1;
}
