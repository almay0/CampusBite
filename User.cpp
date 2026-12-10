#include "User.h"
#include "Exceptions.h"
#include <iostream>
using namespace std;

User::User(int id, string username, string useremail, string userpassword) {
    if (username == "" || useremail == "" || userpassword == "")
        throw InvalidInputException("name email and password cannot be empty");

    userID= id;
    name= username;
    email= useremail;
    password= userpassword;
}


User::~User() {
}
bool User::login(string enteredemail, string enteredpassword) const {
    if (email== enteredemail && password== enteredpassword)
        return true;
    return false;
}

void User::logout() const {
    cout<< name << " logged out" << endl;
}


void User::changePassword(string oldpassword, string newpassword) {
    if (oldpassword!= password)
        throw InvalidInputException("the old password is wrong");
    if (newpassword.size() < 4)
        throw InvalidInputException("new password must have at least 4 characters");

    password= newpassword;
    cout << "password changed successfully" << endl;
}

void User::displayInfo() const {
    cout << "User: " << name << " (" << email << ")" << endl;
}

int User::getUserID() const {return userID;}
string User::getName() const {return name;}
string User::getEmail() const {return email;}