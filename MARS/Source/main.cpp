#include "SFMLApplication.h"

#include <exception>
#include <iostream>

int main() {
    try {
        mars::SFMLApplication app;
        return app.run();
    } catch (const std::exception& error) {
        std::cerr << "MARS could not start: " << error.what() << '\n';
        return 1;
    }
}
