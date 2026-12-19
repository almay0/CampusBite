#include "Order.h"
#include "Exceptions.h"
#include "Utils.h"

#include <iomanip>

std::string statusToString(OrderStatus status) {
    switch (status) {
        case OrderStatus::PENDING:          return "Pending payment";
        case OrderStatus::PAID:             return "Paid - sent to admin";
        case OrderStatus::PREPARING:        return "Preparing";
        case OrderStatus::READY_FOR_PICKUP: return "Ready for pickup";
        case OrderStatus::COLLECTED:        return "Collected";
    }
    return "Unknown";
}

//  OrderItem 
OrderItem::OrderItem(int id, const std::string& itemName, double price, int qty)
    : itemID(id), name(itemName), unitPrice(price), quantity(qty) {}

int OrderItem::getItemID() const { return itemID; }
std::string OrderItem::getName() const { return name; }
double OrderItem::getUnitPrice() const { return unitPrice; }
int OrderItem::getQuantity() const { return quantity; }
double OrderItem::getSubtotal() const { return unitPrice * quantity; }
void OrderItem::addQuantity(int extra) { quantity += extra; }

// Order 
Order::Order(int id, int studentId, const std::string& studentFullName)
    : orderID(id), studentUserID(studentId), studentName(studentFullName),
      payment(nullptr), status(OrderStatus::PENDING) {}

Order::~Order() {
    delete payment;              // safe even when payment is nullptr
}

Order& Order::operator+=(const FoodItem& item) {
    if (status != OrderStatus::PENDING)
        throw InvalidInputException("You cannot change an order that is already paid.");
    if (!item.checkAvailability())
        throw ItemUnavailableException(item.getItemName());

    for (OrderItem& line : items) {
        if (line.getItemID() == item.getItemID()) {
            line.addQuantity(1);
            return *this;
        }
    }
    items.push_back(OrderItem(item.getItemID(), item.getItemName(), item.getPrice(), 1));
    return *this;
}

void Order::processPayment(Payment* newPayment, Student& student) {
    if (items.empty()) {
        delete newPayment;
        throw InvalidInputException("The order is empty.");
    }
    if (status != OrderStatus::PENDING) {
        delete newPayment;
        throw InvalidInputException("This order is already paid.");
    }
    try {
        newPayment->pay(student);
    } catch (...) {
        delete newPayment;       // payment failed, so we clean up and pass the error on
        throw;
    }
    payment = newPayment;
    status = OrderStatus::PAID;
}

void Order::advanceStatus() {
    switch (status) {
        case OrderStatus::PENDING:
            throw InvalidInputException("This order is not paid yet.");
        case OrderStatus::PAID:
            status = OrderStatus::PREPARING; break;
        case OrderStatus::PREPARING:
            status = OrderStatus::READY_FOR_PICKUP; break;
        case OrderStatus::READY_FOR_PICKUP:
            status = OrderStatus::COLLECTED; break;
        case OrderStatus::COLLECTED:
            throw InvalidInputException("This order is already collected.");
    }
}

double Order::getTotal() const {
    double total = 0;
    for (const OrderItem& line : items)
        total += line.getSubtotal();
    return total;
}

bool Order::isEmpty() const { return items.empty(); }
int Order::getOrderID() const { return orderID; }
int Order::getStudentUserID() const { return studentUserID; }
OrderStatus Order::getStatus() const { return status; }
const Payment* Order::getPayment() const { return payment; }

std::ostream& operator<<(std::ostream& os, const Order& order) {
    os << "\n------ ORDER #" << order.orderID << " ------\n"
       << "Student : " << order.studentName << "\n"
       << "Status  : " << statusToString(order.status) << "\n";
    int number = 1;
    for (const OrderItem& line : order.items) {
        os << " " << number++ << ". " << std::left << std::setw(18) << line.getName()
           << "x" << std::setw(4) << line.getQuantity() << money(line.getSubtotal()) << "\n";
    }
    os << "Total   : " << money(order.getTotal()) << "\n";
    if (order.payment != nullptr)
        os << "Payment : " << order.payment->getMethodName() << "\n";
    return os;
}
