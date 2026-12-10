#ifndef UTILS_H
#define UTILS_H

#include <iomanip>
#include <sstream>
#include <string>

// Small helper: shows a number as money, for example 1.500 OMR
inline std::string money(double amount) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(3) << amount << " OMR";
    return out.str();
}

#endif
