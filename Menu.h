#ifndef MENU_H
#define MENU_H

#include "FoodItem.h"

#include <string>
#include <vector>

// The Menu OWNS many FoodItem objects (composition).
// It keeps pointers, so the destructor must delete them.
class Menu {
private:
    std::vector<FoodItem*> items;
    int nextItemID;

public:
    Menu();
    ~Menu();
    Menu(const Menu&) = delete;              // copying would copy pointers = danger
    Menu& operator=(const Menu&) = delete;

    FoodItem* addItem(const std::string& name, double price, const std::string& category);
    void removeItem(int itemID);
    FoodItem* findItem(int itemID) const;    // returns nullptr if not found
    std::vector<std::string> getCategories() const;

    void displayMenu() const;
    void displayByCategory(const std::string& category) const;
    void searchByName(const std::string& keyword) const;   // finds items whose name contains the keyword
};

#endif
