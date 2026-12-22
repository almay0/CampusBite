#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H
#include <stdexcept>
#include <string>
using namespace std;

class CampusBiteException : public runtime_error {
public:
    CampusBiteException(string msg) : runtime_error(msg) {}
};
class InvalidLoginException : public CampusBiteException {
public:
    InvalidLoginException() : CampusBiteException("Wrong email or password.") {}
};
class ItemUnavailableException : public CampusBiteException {
public:
    ItemUnavailableException(string itemName)
        : CampusBiteException("Sorry, '" + itemName + "' is not available right now.") {}
};
class InsufficientBalanceException : public CampusBiteException {
public:
    InsufficientBalanceException()
        : CampusBiteException("Not enough balance in your wallet. Please top up.") {}
};
class PaymentFailedException : public CampusBiteException {
public:
    PaymentFailedException(string reason) : CampusBiteException("Payment failed: " + reason) {}
};
class InvalidInputException : public CampusBiteException {
public:
    InvalidInputException(string reason) : CampusBiteException(reason) {}
};

#endif
