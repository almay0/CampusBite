#include "Payment.h"
#include "Exceptions.h"
#include "Utils.h"
#include <iostream>
using namespace std;
int Payment::receiptCounter = 1000;
Payment::Payment(double paymentAmount)
    : amount(paymentAmount), successful(false), receiptNumber(0) {}

Payment::~Payment() {}

void Payment::printReceipt() const {
    cout << "\n------- RECEIPT #" << receiptNumber << " -------\n"
              << "Method : " << getMethodName() << "\n"
              << "Amount : " << money(amount) << "\n"
              << "Status : " << (successful ? "SUCCESS" : "FAILED") << "\n";
}

double Payment::getAmount() const { return amount; }
bool Payment::isSuccessful() const { return successful; }
WalletPayment::WalletPayment(double paymentAmount) : Payment(paymentAmount) {}
void WalletPayment::pay(Student& student) {
    student.deductBalance(amount);
    successful = true;
    receiptNumber = ++receiptCounter;     
}

string WalletPayment::getMethodName() const { return "Wallet"; }
CardPayment::CardPayment(double paymentAmount, const string& card)
    : Payment(paymentAmount), cardNumber(card) {}

void CardPayment::pay(Student&) {
    bool allDigits = true;
    int length = cardNumber.size();
    int i = 0;
    while (i < length) {
        if (cardNumber[i] < '0' || cardNumber[i] > '9')
            allDigits = false;
        i++;
    }
    if (cardNumber.size() != 16 || !allDigits)
        throw PaymentFailedException("the card number must have exactly 16 digits.");

    successful = true;
    receiptNumber = ++receiptCounter;   
}
string CardPayment::getMethodName() const { return "Card"; }

void CardPayment::printReceipt() const {
    Payment::printReceipt();
    cout << "Card   : **** **** **** " << cardNumber.substr(12) << "\n";
}
