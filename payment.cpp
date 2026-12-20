#include "Payment.h"
#include "Exceptions.h"
#include "Utils.h"
#include <algorithm>
#include <cctype>
#include <iostream>
int Payment::receiptCounter = 1000;
Payment::Payment(double paymentAmount)
    : amount(paymentAmount), successful(false), receiptNumber(0) {}

Payment::~Payment() {}

void Payment::printReceipt() const {
    std::cout << "\n------- RECEIPT #" << receiptNumber << " -------\n"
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

std::string WalletPayment::getMethodName() const { return "Wallet"; }
CardPayment::CardPayment(double paymentAmount, const std::string& card)
    : Payment(paymentAmount), cardNumber(card) {}

void CardPayment::pay(Student&) {
    bool allDigits = std::all_of(cardNumber.begin(), cardNumber.end(),
                                 [](unsigned char c) { return std::isdigit(c); });
    if (cardNumber.size() != 16 || !allDigits)
        throw PaymentFailedException("the card number must have exactly 16 digits.");

    successful = true;
    receiptNumber = ++receiptCounter;   
}
std::string CardPayment::getMethodName() const { return "Card"; }

void CardPayment::printReceipt() const {
    Payment::printReceipt();
    std::cout << "Card   : **** **** **** " << cardNumber.substr(12) << "\n";
}
