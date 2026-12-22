#include "CampusBiteSystem.h"
#include <exception>
#include <iostream>
using namespace std;

int main() {
    try {
        CampusBiteSystem system;
        system.run();
    } catch (const exception& e) {
        cout << "\nProgram stopped: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
