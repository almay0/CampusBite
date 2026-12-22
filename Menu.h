#ifndef MENU_H
#define MENU_H
#include "FoodItem.h"
#include <string>
using namespace std;

class Menu {
private:
    FoodItem* items[100];
    int itemCount;
    int nextItemID;

public:
    Menu();
    ~Menu();

    FoodItem* addItem(string name, double price, string category);
    void removeItem(int itemID);
    FoodItem* findItem(int itemID) const;    

    void displayMenu() const;
    void displayCategories() const;
    void displayByCategory(string category) const;
};

#endif
