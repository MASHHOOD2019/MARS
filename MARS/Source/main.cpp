#include "Application.h"
#include <iostream>

int main() {
    try {
        mars::Application app;
        app.initialize();
        app.run();
        app.shutdown();
    } catch (const std::exception& ex) {
        std::cerr << "Fatal application error: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
