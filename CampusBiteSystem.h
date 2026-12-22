#ifndef CAMPUSBITESYSTEM_H
#define CAMPUSBITESYSTEM_H
#include "Admin.h"
#include "Menu.h"
#include "Order.h"
#include "Student.h"
#include <string>
using namespace std;

class CampusBiteSystem {
private:
    Menu menu;
    Admin* admin;
    Student* students[100];
    int studentCount;
    Order* orders[100];
    int orderCount;
    int nextUserID;
    int nextOrderID;

    void loadSampleData();
    bool emailExists(string email) const;
    Order* findOrder(int orderID) const;

    void registerStudent();
    void login();

    void studentMenu(Student* student);
    void checkoutCart(Student& student, Order* cart);
    void showStudentOrders(const Student& student) const;

    void adminMenu();
    void showAllOrders() const;
    void showReport() const;

public:
    CampusBiteSystem();
    ~CampusBiteSystem();

    void run();
};

#endif
