#ifndef ORDER_H
#define ORDER_H

#include "FoodItem.h"
#include "Payment.h"
#include "Student.h"

#include <iostream>
#include <string>
#include <vector>

enum class OrderStatus { PENDING, PAID, PREPARING, READY_FOR_PICKUP, COLLECTED };

std::string statusToString(OrderStatus status);

// One line inside an order (for example: Burger x2).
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

// An Order HAS many OrderItems and HAS one Payment (composition).
class Order {
private:
    int orderID;
    int studentUserID;
    std::string studentName;
    std::vector<OrderItem> items;
    Payment* payment;            // owned by the order, deleted in the destructor
    OrderStatus status;

public:
    Order(int id, int studentId, const std::string& studentFullName);
    ~Order();
    Order(const Order&) = delete;
    Order& operator=(const Order&) = delete;

    // Operator overloading: cart += item   adds ONE piece of the item
    Order& operator+=(const FoodItem& item);

    void processPayment(Payment* newPayment, Student& student);
    void advanceStatus();        // PAID -> PREPARING -> READY -> COLLECTED

    double getTotal() const;
    bool isEmpty() const;
    int getOrderID() const;
    int getStudentUserID() const;
    OrderStatus getStatus() const;
    const Payment* getPayment() const;

    friend std::ostream& operator<<(std::ostream& os, const Order& order);
};
#endif
