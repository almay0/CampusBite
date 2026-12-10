#ifndef USER_H
#define USER_H
#include <string>
using namespace std;

class User {
protected:
    int userID;
    string name;
    string email;
    string password;

public:
    User(int id, string username, string useremail, string userpassword);
    virtual ~User();

    bool login(string enteredemail, string enteredpassword) const;
    void logout() const;
    void changePassword(string oldpassword, string newpassword);

    virtual void displayInfo() const;
    virtual string getRole() const = 0;

    int getUserID() const;
    string getName() const;
    string getEmail() const;
};

#endif