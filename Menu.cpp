#include "Menu.h"
#include "Exceptions.h"
#include <iostream>
using namespace std;

string toLowerText(string text) {
    int length = text.size();
    int i = 0;
    while (i < length) {
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = text[i] + 32;
        i++;
    }
    return text;
}

void printHeader() {
    cout << "\nID | Name | Category | Price | Status\n"
         << "----------------------------------------\n";
}

Menu::Menu() : itemCount(0), nextItemID(1) {}

Menu::~Menu() {
    int i = 0;
    while (i < itemCount) {
        delete items[i];
        i++;
    }
}

FoodItem* Menu::addItem(string name, double price, string category) {
    if (itemCount == 100)
        throw InvalidInputException("The menu is full.");
    FoodItem* item = new FoodItem(nextItemID, name, price, category);
    items[itemCount] = item;
    itemCount++;
    nextItemID++;
    return item;
}

void Menu::removeItem(int itemID) {
    int i = 0;
    while (i < itemCount) {
        if (items[i]->getItemID() == itemID) {
            delete items[i];
            while (i < itemCount - 1) {
                items[i] = items[i + 1];
                i++;
            }
            itemCount--;
            return;
        }
        i++;
    }
    throw InvalidInputException("Item not found.");
}

FoodItem* Menu::findItem(int itemID) const {
    int i = 0;
    while (i < itemCount) {
        if (items[i]->getItemID() == itemID)
            return items[i];
        i++;
    }
    return nullptr;
}

void Menu::displayMenu() const {
    if (itemCount == 0) {
        cout << "The menu is empty.\n";
        return;
    }
    printHeader();
    int i = 0;
    while (i < itemCount) {
        items[i]->displayItem();
        i++;
    }
}

void Menu::displayCategories() const {
    cout << "Categories:";
    int i = 0;
    while (i < itemCount) {
        bool shown = false;
        int j = 0;
        while (j < i) {
            if (items[j]->getCategory() == items[i]->getCategory())
                shown = true;
            j++;
        }
        if (!shown)
            cout << " [" << items[i]->getCategory() << "]";
        i++;
    }
    cout << "\n";
}

void Menu::displayByCategory(string category) const {
    bool found = false;
    int i = 0;
    while (i < itemCount) {
        if (toLowerText(items[i]->getCategory()) == toLowerText(category)) {
            if (!found) printHeader();
            items[i]->displayItem();
            found = true;
        }
        i++;
    }
    if (!found)
        cout << "No items found in this category.\n";
}
