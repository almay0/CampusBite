#ifndef ORDER_H
#define ORDER_H

#include "FoodItem.h"
#include "Payment.h"
#include "Student.h"

#include <iostream>
#include <string>
#include <vector>

class OrderItem {
private:
    int itemID;
    std::string name;
    double unitPrice;
    int quantity;

public:
    OrderItem(int id, const std::string& itemName, double price, int qty);

    int getItemID() const;
    std::string getName() const;
    double getUnitPrice() const;
    int getQuantity() const;
    double getSubtotal() const;
    void addQuantity(int extra);
};

class Order {
private:
    int orderID;
    int studentUserID;
    std::string studentName;
    std::vector<OrderItem> items;
    Payment* payment;
    std::string status;

public:
    Order(int id, int studentId, const std::string& studentFullName);
    ~Order();

    Order& operator+=(const FoodItem& item);
    void addItem(const FoodItem& item);
    void display() const;

    void processPayment(Payment* newPayment, Student& student);
    void advanceStatus();

    double getTotal() const;
    bool isEmpty() const;
    int getOrderID() const;
    int getStudentUserID() const;
    std::string getStatus() const;
    const Payment* getPayment() const;

    friend std::ostream& operator<<(std::ostream& os, const Order& order);
};
#endif
