#include "FoodItem.h"
#include "Exceptions.h"
#include "Utils.h"

#include <iomanip>

FoodItem::FoodItem(int id, const std::string& name, double itemPrice,
                   const std::string& cat, bool isAvailable)
    : itemID(id), itemName(name), price(0), category(cat), available(isAvailable) {
    if (name.empty() || cat.empty())
        throw InvalidInputException("Item name and category cannot be empty.");
    updatePrice(itemPrice);    // this also checks that the price is not negative
}

FoodItem::~FoodItem() {}

int FoodItem::getItemID() const { return itemID; }
std::string FoodItem::getItemName() const { return itemName; }
double FoodItem::getPrice() const { return price; }
std::string FoodItem::getCategory() const { return category; }

void FoodItem::updatePrice(double newPrice) {
    if (newPrice < 0)
        throw InvalidInputException("Price cannot be negative.");
    price = newPrice;
}

void FoodItem::setAvailability(bool isAvailable) { available = isAvailable; }
bool FoodItem::checkAvailability() const { return available; }

void FoodItem::displayItem() const { std::cout << *this << "\n"; }

bool FoodItem::operator==(const FoodItem& other) const {
    return itemID == other.itemID;
}

std::ostream& operator<<(std::ostream& os, const FoodItem& item) {
    os << std::left << std::setw(5) << item.itemID
       << std::setw(20) << item.itemName
       << std::setw(11) << item.category
       << std::setw(12) << money(item.price)
       << (item.available ? "Available" : "Sold out");
    return os;
}
