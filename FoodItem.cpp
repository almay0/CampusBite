#include "FoodItem.h"
#include "Exceptions.h"
#include "Utils.h"
using namespace std;

FoodItem::FoodItem(int id, const string& name, double itemPrice,
                   const string& cat, bool isAvailable)
    : itemID(id), itemName(name), price(0), category(cat), available(isAvailable) {
    if (name == "" || cat == "")
        throw InvalidInputException("Item name and category cannot be empty.");
    updatePrice(itemPrice);   
}

FoodItem::~FoodItem() {}

int FoodItem::getItemID() const { return itemID; }
string FoodItem::getItemName() const { return itemName; }
double FoodItem::getPrice() const { return price; }
string FoodItem::getCategory() const { return category; }

void FoodItem::updatePrice(double newPrice) {
    if (newPrice < 0)
        throw InvalidInputException("Price cannot be negative.");
    price = newPrice;
}

void FoodItem::setAvailability(bool isAvailable) { available = isAvailable; }
bool FoodItem::checkAvailability() const { return available; }

void FoodItem::displayItem() const {
    cout << itemID << " | " << itemName << " | " << category
         << " | " << money(price) << " | ";
    if (available)
        cout << "Available\n";
    else
        cout << "Sold out\n";
}
