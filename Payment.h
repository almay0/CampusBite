#ifndef PAYMENT_H
#define PAYMENT_H
#include "Student.h"
#include <string>
using namespace std;
class Payment {
protected:
    double amount;
    bool successful;
    int receiptNumber;
    static int receiptCounter;       
public:
    Payment(double paymentAmount);
    virtual ~Payment();
    virtual void pay(Student& student) = 0;
    virtual string getMethodName() const = 0;
    virtual void printReceipt() const;
    double getAmount() const;
    bool isSuccessful() const;
};
class WalletPayment : public Payment {
public:
    WalletPayment(double paymentAmount);
    void pay(Student& student) override;
    string getMethodName() const override;
};
class CardPayment : public Payment {
private:
    string cardNumber;

public:
    CardPayment(double paymentAmount, const string& card);
    void pay(Student& student) override;
    string getMethodName() const override;
    void printReceipt() const override;
};
#endif

