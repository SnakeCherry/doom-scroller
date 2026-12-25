#include "Backend/Application.hpp"
#include "Backend/Logger/logger.hpp"

#include <iostream>

Logger logger;
int main() try {
    Application app;
    app.run();
    app.shutdown();
    return 0;
} catch (const std::exception& error) {
    std::cerr << "EYE failed: " << error.what() << '\n';
    return 1;
}
