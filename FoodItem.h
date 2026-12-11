#ifndef FOODITEM_H
#define FOODITEM_H

#include <iostream>
#include <string>

// Stores the information of ONE food item on the menu.
class FoodItem {
private:                       // Encapsulation: data is private
    int itemID;
    std::string itemName;
    double price;
    std::string category;
    bool available;

public:
    FoodItem(int id, const std::string& name, double itemPrice,
             const std::string& cat, bool isAvailable = true);
    ~FoodItem();

    // Getters
    int getItemID() const;
    std::string getItemName() const;
    double getPrice() const;
    std::string getCategory() const;

    // Setters / actions (they check the data before changing it)
    void updatePrice(double newPrice);
    void setAvailability(bool isAvailable);
    bool checkAvailability() const;
    void displayItem() const;

    // Operator overloading
    bool operator==(const FoodItem& other) const;   // same ID = same item
    friend std::ostream& operator<<(std::ostream& os, const FoodItem& item);
};

#endif
