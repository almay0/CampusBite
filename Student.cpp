#include "Student.h"
#include "Exceptions.h"
#include "Utils.h"
#include <iostream>
using namespace std;

Student::Student(int id, string userName, string userEmail, string userPassword,
                 string uniID, double startBalance)
    : User(id, userName, userEmail, userPassword) {
    if (uniID == "")
        throw InvalidInputException("Student ID cannot be empty.");

    studentID = uniID;
    if (startBalance > 0)
        balance = startBalance;
    else
        balance = 0;
}

void Student::displayInfo() const {
    cout << "Student: " << name << " | ID: " << studentID
         << " | Wallet: " << money(balance) << endl;
}

string Student::getRole() const {
    return "Student";
}

void Student::browseFood(const Menu& menu) const {
    menu.displayMenu();
}

string Student::getStudentID() const { return studentID; }
double Student::getBalance() const { return balance; }

void Student::addBalance(double amount) {
    if (amount <= 0)
        throw InvalidInputException("Top-up amount must be more than 0.");
    balance = balance + amount;
}

void Student::deductBalance(double amount) {
    if (amount > balance)
        throw InsufficientBalanceException();
    balance = balance - amount;
}