#ifndef ADMIN_H
#define ADMIN_H
#include "User.h"
#include "Menu.h"
using namespace std;
class Admin : public User {
private:
    string adminID;
    int accessLevel;

public:
    Admin(int id, string userName, string userEmail, string userPassword,
          string staffID, int level);

    void displayInfo() const override;
    string getRole() const override;

    FoodItem* addFoodItem(Menu& menu, string itemName, double price, string category) const;
    void removeFoodItem(Menu& menu, int itemID) const;
    void updateFoodItem(Menu& menu, int itemID, double newPrice) const;
    void setItemAvailability(Menu& menu, int itemID, bool available) const;
    int getAccessLevel() const;
};
#endif