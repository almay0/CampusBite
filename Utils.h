#ifndef UTILS_H
#define UTILS_H
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;

inline string money(double amount) {
    int baisa = amount * 1000 + 0.5;   
    stringstream ss;
    ss << baisa / 1000 << "." << setfill('0') << setw(3) << baisa % 1000 << " OMR";
    return ss.str();
}

#endif
