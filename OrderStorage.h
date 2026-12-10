#ifndef ORDERSTORAGE_H
#define ORDERSTORAGE_H

#include <fstream>
#include <string>

// Adds one order to the end of orders.txt
inline bool saveOrder(int orderId, const std::string& studentName,
                      double total, const std::string& status) {
    std::ofstream file("orders.txt", std::ios::app); // append, don't erase
    if (!file) {
        return false; // file could not be opened
    }
    file << orderId << "," << studentName << ","
         << total << "," << status << "\n";
    return file.good();
}

#endif
