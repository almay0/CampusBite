#ifndef FOODITEM_H
#define FOODITEM_H

#include <iostream>
#include <string>


class FoodItem {
private:                      
    int itemID;
    std::string itemName;
    double price;
    std::string category;
    bool available;

public:
    FoodItem(int id, const std::string& name, double itemPrice,
             const std::string& cat, bool isAvailable = true);
    ~FoodItem();

   
    int getItemID() const;
    std::string getItemName() const;
    double getPrice() const;
    std::string getCategory() const;

    
    void updatePrice(double newPrice);
    void setAvailability(bool isAvailable);
    bool checkAvailability() const;
    void displayItem() const;

    bool operator==(const FoodItem& other) const;   
    friend std::ostream& operator<<(std::ostream& os, const FoodItem& item);
};

#endif
