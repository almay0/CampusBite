#include "CampusBiteSystem.h"

#include <exception>
#include <iostream>

int main() {
    try {
        CampusBiteSystem system;
        system.run();
    } catch (const std::exception& e) {
        std::cerr << "\nProgram stopped: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
