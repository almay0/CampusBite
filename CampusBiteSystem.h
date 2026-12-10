#ifndef CAMPUSBITESYSTEM_H
#define CAMPUSBITESYSTEM_H

#include "Admin.h"
#include "Menu.h"
#include "Order.h"
#include "Student.h"
#include "User.h"

#include <string>
#include <vector>

// The main controller. It HAS a Menu, many Users and many Orders (composition).
class CampusBiteSystem {
private:
    Menu menu;
    std::vector<User*> users;        // can hold Student* and Admin* (polymorphism)
    std::vector<Order*> orders;
    int nextUserID;
    int nextOrderID;

    void loadSampleData();
    bool emailExists(const std::string& email) const;
    Order* findOrder(int orderID) const;

    void registerStudent();
    User* loginUser();

    void studentMenu(Student* student);
    void checkoutCart(Student& student, Order*& cart);
    void showStudentOrders(const Student& student) const;

    void adminMenu(Admin* admin);
    void showAllOrders() const;
    void showReport() const;

public:
    CampusBiteSystem();
    ~CampusBiteSystem();
    CampusBiteSystem(const CampusBiteSystem&) = delete;
    CampusBiteSystem& operator=(const CampusBiteSystem&) = delete;

    void run();
};

#endif
