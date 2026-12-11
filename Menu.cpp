#include "Menu.h"
#include "Exceptions.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>

namespace {
std::string toLower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return text;
}

void printHeader() {
    std::cout << "\n" << std::left << std::setw(5) << "ID" << std::setw(20) << "Name"
              << std::setw(11) << "Category" << std::setw(12) << "Price" << "Status\n"
              << std::string(60, '-') << "\n";
}
}

Menu::Menu() : nextItemID(1) {}

Menu::~Menu() {
    for (FoodItem* item : items)
        delete item;                 // free the memory we created with 'new'
    items.clear();
}

FoodItem* Menu::addItem(const std::string& name, double price, const std::string& category) {
    FoodItem* item = new FoodItem(nextItemID, name, price, category);
    items.push_back(item);
    nextItemID++;
    return item;
}

void Menu::removeItem(int itemID) {
    for (std::size_t i = 0; i < items.size(); i++) {
        if (items[i]->getItemID() == itemID) {
            delete items[i];
            items.erase(items.begin() + i);
            return;
        }
    }
    throw InvalidInputException("Item not found.");
}

FoodItem* Menu::findItem(int itemID) const {
    for (FoodItem* item : items)
        if (item->getItemID() == itemID)
            return item;
    return nullptr;
}

std::vector<std::string> Menu::getCategories() const {
    std::vector<std::string> categories;
    for (const FoodItem* item : items) {
        if (std::find(categories.begin(), categories.end(), item->getCategory()) == categories.end())
            categories.push_back(item->getCategory());
    }
    return categories;
}

void Menu::displayMenu() const {
    if (items.empty()) {
        std::cout << "The menu is empty.\n";
        return;
    }
    printHeader();
    for (const FoodItem* item : items)
        std::cout << *item << "\n";
}

void Menu::displayByCategory(const std::string& category) const {
    bool found = false;
    for (const FoodItem* item : items) {
        if (toLower(item->getCategory()) == toLower(category)) {
            if (!found) printHeader();
            std::cout << *item << "\n";
            found = true;
        }
    }
    if (!found)
        std::cout << "No items found in this category.\n";
}

// Shows every item whose name contains the keyword (upper/lower case does not matter).
// Example: "pizza" finds "Pizza Slice".
void Menu::searchByName(const std::string& keyword) const {
    if (keyword.empty())
        throw InvalidInputException("Please type a name to search for.");

    bool found = false;
    for (const FoodItem* item : items) {
        if (toLower(item->getItemName()).find(toLower(keyword)) != std::string::npos) {
            if (!found) printHeader();     // print the table header only once
            std::cout << *item << "\n";
            found = true;
        }
    }
    if (!found)
        std::cout << "No item matches \"" << keyword << "\".\n";
}
