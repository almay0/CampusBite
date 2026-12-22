#ifndef UTILS_H
#define UTILS_H
#include <iomanip>
#include <sstream>
#include <string>

inline std::string money(double amount) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(3) << amount << " OMR";
    return out.str();
}

#endif
