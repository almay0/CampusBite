#ifndef STUDENT_H
#define STUDENT_H
#include "User.h"
#include "Menu.h"
using namespace std;
class Student:public User {
private:
    string studentID;
    double balance;

public:
    Student(int id, string userName, string userEmail, string userPassword,
            string uniID, double startBalance = 0);

    void displayInfo() const override;
    string getRole() const override;

    void browseFood(const Menu& menu) const;
    string getStudentID() const;

    double getBalance() const;
    void addBalance(double amount);
    void deductBalance(double amount);
};
#endif