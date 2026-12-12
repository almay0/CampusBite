
#ifndef PAYMENT_H
#define PAYMENT_H

#include "Student.h"

#include <string>

class Payment {
protected:
    double amount;
    bool successful;
    int receiptNumber;
    static int receiptCounter;       

public:
    explicit Payment(double paymentAmount);
    virtual ~Payment();

    virtual void pay(Student& student) = 0;
    virtual std::string getMethodName() const = 0;
    virtual void printReceipt() const;

    double getAmount() const;
    bool isSuccessful() const;
};


class WalletPayment : public Payment {
public:
    explicit WalletPayment(double paymentAmount);
    void pay(Student& student) override;
    std::string getMethodName() const override;
};


class CardPayment : public Payment {
private:
    std::string cardNumber;

public:
    CardPayment(double paymentAmount, const std::string& card);
    void pay(Student& student) override;
    std::string getMethodName() const override;
    void printReceipt() const override;
};

#endif
