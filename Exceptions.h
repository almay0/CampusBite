#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

class CampusBiteException : public std::exception {
protected:
    std::string message;

public:
    explicit CampusBiteException(const std::string& msg) : message(msg) {}
    virtual ~CampusBiteException() noexcept {}
    const char* what() const noexcept override { return message.c_str(); }
};

class InvalidLoginException : public CampusBiteException {
public:
    InvalidLoginException() : CampusBiteException("Wrong email or password.") {}
};

class ItemUnavailableException : public CampusBiteException {
public:
    explicit ItemUnavailableException(const std::string& itemName)
        : CampusBiteException("Sorry, '" + itemName + "' is not available right now.") {}
};

class InsufficientBalanceException : public CampusBiteException {
public:
    InsufficientBalanceException()
        : CampusBiteException("Not enough balance in your wallet. Please top up.") {}
};

class PaymentFailedException : public CampusBiteException {
public:
    explicit PaymentFailedException(const std::string& reason)
        : CampusBiteException("Payment failed: " + reason) {}
};

class InvalidInputException : public CampusBiteException {
public:
    explicit InvalidInputException(const std::string& reason)
        : CampusBiteException(reason) {}
};

#endif
