#ifndef FOODITEM_H
#define FOODITEM_H

#include <iostream>
#include <string>
using namespace std;


class FoodItem {
private:                      
    int itemID;
    string itemName;
    double price;
    string category;
    bool available;

public:
    FoodItem(int id, const string& name, double itemPrice,
             const string& cat, bool isAvailable = true);
    ~FoodItem();

   
    int getItemID() const;
    string getItemName() const;
    double getPrice() const;
    string getCategory() const;

    
    void updatePrice(double newPrice);
    void setAvailability(bool isAvailable);
    bool checkAvailability() const;
    void displayItem() const;
};

#endif
