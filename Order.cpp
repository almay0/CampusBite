#include "Order.h"
#include "Exceptions.h"
#include "Utils.h"

OrderItem::OrderItem(int id, const std::string& itemName, double price, int qty)
    : itemID(id), name(itemName), unitPrice(price), quantity(qty) {}

int OrderItem::getItemID() const { return itemID; }
std::string OrderItem::getName() const { return name; }
double OrderItem::getUnitPrice() const { return unitPrice; }
int OrderItem::getQuantity() const { return quantity; }
double OrderItem::getSubtotal() const { return unitPrice * quantity; }
void OrderItem::addQuantity(int extra) { quantity += extra; }

Order::Order(int id, int studentId, const std::string& studentFullName)
    : orderID(id), studentUserID(studentId), studentName(studentFullName),
      payment(nullptr), status("Pending payment") {}

Order::~Order() {
    delete payment;
}

Order& Order::operator+=(const FoodItem& item) {
    if (status != "Pending payment")
        throw InvalidInputException("You cannot change an order that is already paid.");
    if (!item.checkAvailability())
        throw ItemUnavailableException(item.getItemName());

    for (unsigned int i = 0; i < items.size(); i++) {
        if (items[i].getItemID() == item.getItemID()) {
            items[i].addQuantity(1);
            return *this;
        }
    }
    items.push_back(OrderItem(item.getItemID(), item.getItemName(), item.getPrice(), 1));
    return *this;
}

void Order::addItem(const FoodItem& item) {
    *this += item;
}

void Order::display() const {
    std::cout << *this;
}

void Order::processPayment(Payment* newPayment, Student& student) {
    if (items.size() == 0) {
        delete newPayment;
        throw InvalidInputException("The order is empty.");
    }
    if (status != "Pending payment") {
        delete newPayment;
        throw InvalidInputException("This order is already paid.");
    }
    try {
        newPayment->pay(student);
    } catch (...) {
        delete newPayment;
        throw;
    }
    payment = newPayment;
    status = "Paid - sent to admin";
}

void Order::advanceStatus() {
    if (status == "Pending payment")
        throw InvalidInputException("This order is not paid yet.");
    else if (status == "Paid - sent to admin")
        status = "Preparing";
    else if (status == "Preparing")
        status = "Ready for pickup";
    else if (status == "Ready for pickup")
        status = "Collected";
    else
        throw InvalidInputException("This order is already collected.");
}

double Order::getTotal() const {
    double total = 0;
    for (unsigned int i = 0; i < items.size(); i++)
        total += items[i].getSubtotal();
    return total;
}

bool Order::isEmpty() const { return items.size() == 0; }
int Order::getOrderID() const { return orderID; }
int Order::getStudentUserID() const { return studentUserID; }
std::string Order::getStatus() const { return status; }
const Payment* Order::getPayment() const { return payment; }

std::ostream& operator<<(std::ostream& os, const Order& order) {
    os << "\n------ ORDER #" << order.orderID << " ------\n"
       << "Student : " << order.studentName << "\n"
       << "Status  : " << order.status << "\n";
    for (unsigned int i = 0; i < order.items.size(); i++) {
        os << " " << i + 1 << ". " << order.items[i].getName()
           << " x" << order.items[i].getQuantity()
           << " = " << money(order.items[i].getSubtotal()) << "\n";
    }
    os << "Total   : " << money(order.getTotal()) << "\n";
    if (order.payment != nullptr)
        os << "Payment : " << order.payment->getMethodName() << "\n";
    return os;
}
