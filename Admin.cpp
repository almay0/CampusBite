#include "Admin.h"
#include "Exceptions.h"
#include <iostream>
using namespace std;
Admin::Admin(int id, string userName, string userEmail, string userPassword,
             string staffID, int level)
    : User(id, userName, userEmail, userPassword) {
    adminID = staffID;
    accessLevel = level;
}

void Admin::displayInfo() const {
    cout << "Admin: " << name << " | Staff ID: " << adminID
         << " | Access level: " << accessLevel << endl;
}
string Admin::getRole() const {
    return "Admin";
}

FoodItem* Admin::addFoodItem(Menu& menu, string itemName, double price, string category) const {
    return menu.addItem(itemName, price, category);
}

void Admin::removeFoodItem(Menu& menu, int itemID) const {
    menu.removeItem(itemID);
}

void Admin::updateFoodItem(Menu& menu, int itemID, double newPrice) const {
    FoodItem* item = menu.findItem(itemID);  
    if (item == nullptr)                        
        throw InvalidInputException("Item not found.");
    item->updatePrice(newPrice);
}

void Admin::setItemAvailability(Menu& menu, int itemID, bool available) const {
    FoodItem* item = menu.findItem(itemID);
    if (item == nullptr)
        throw InvalidInputException("Item not found.");
    item->setAvailability(available);
}
int Admin::getAccessLevel() const { return accessLevel; }