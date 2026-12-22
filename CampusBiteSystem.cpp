#include "CampusBiteSystem.h"
#include "Exceptions.h"
#include "Payment.h"
#include "Utils.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

string readLine(string prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line))
        throw runtime_error("Input was closed.");
    return line;
}

int readInt(string prompt) {
    while (true) {
        stringstream ss(readLine(prompt));
        int value;
        char extra;
        if (ss >> value && !(ss >> extra))
            return value;
        cout << "Please enter a whole number.\n";
    }
}

double readDouble(string prompt) {
    while (true) {
        stringstream ss(readLine(prompt));
        double value;
        char extra;
        if (ss >> value && !(ss >> extra))
            return value;
        cout << "Please enter a number (example: 1.500).\n";
    }
}

CampusBiteSystem::CampusBiteSystem() : nextUserID(1), nextOrderID(1) {
    studentCount = 0;
    orderCount = 0;
    loadSampleData();
}

CampusBiteSystem::~CampusBiteSystem() {
    delete admin;
    int i = 0;
    while (i < studentCount) {
        delete students[i];
        i++;
    }
    i = 0;
    while (i < orderCount) {
        delete orders[i];
        i++;
    }
}

void CampusBiteSystem::loadSampleData() {
    admin = new Admin(nextUserID++, "Cafeteria Admin", "admin@campusbite.com",
                              "admin123", "A-001", 2);
    students[studentCount++] = new Student(nextUserID++, "Sample Student", "student@campusbite.com",
                                "1234", "24-0001", 5.000);

    menu.addItem("Burger", 1.500, "Main");
    menu.addItem("Chicken Wrap", 1.200, "Main");
    FoodItem* pizza = menu.addItem("Pizza Slice", 0.800, "Main");
    pizza->setAvailability(false);                
    menu.addItem("French Fries", 0.700, "Snacks");
    menu.addItem("Cookie", 0.400, "Snacks");
    menu.addItem("Orange Juice", 0.600, "Drinks");
    menu.addItem("Water", 0.200, "Drinks");
    menu.addItem("Karak Tea", 0.300, "Drinks");
}

bool CampusBiteSystem::emailExists(string email) const {
    if (admin->getEmail() == email) return true;
    int i = 0;
    while (i < studentCount) {
        if (students[i]->getEmail() == email) return true;
        i++;
    }
    return false;
}

Order* CampusBiteSystem::findOrder(int orderID) const {
    int i = 0;
    while (i < orderCount) {
        if (orders[i]->getOrderID() == orderID) return orders[i];
        i++;
    }
    return nullptr;
}

void CampusBiteSystem::run() {
    bool running = true;
    while (running) {
        cout << "\n=========== CAMPUSBITE ===========\n"
             << " 1. Register as a student\n"
             << " 2. Login\n"
             << " 0. Exit\n";
        int choice = readInt("Choose: ");

        try {
            if (choice == 1) {
                registerStudent();
            } else if (choice == 2) {
                login();
            } else if (choice == 0) {
                running = false;
                cout << "Goodbye!\n";
            } else {
                cout << "Invalid choice.\n";
            }
        } catch (const CampusBiteException& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

void CampusBiteSystem::registerStudent() {
    string name = readLine("Full name: ");
    string email = readLine("Email: ");
    if (emailExists(email))
        throw InvalidInputException("This email is already registered.");
    string password = readLine("Password: ");
    string universityID = readLine("University ID (example 24-0001): ");

    if (studentCount == 100)
        throw InvalidInputException("No space for more students.");
    students[studentCount] = new Student(nextUserID++, name, email, password, universityID);
    studentCount++;
    cout << "Registration successful! You can login now.\n";
}

void CampusBiteSystem::login() {
    string email = readLine("Email: ");
    string password = readLine("Password: ");

    if (admin->login(email, password)) {
        cout << "\nLogin successful!\n";
        admin->displayInfo();
        adminMenu();
        admin->logout();
        return;
    }
    int i = 0;
    while (i < studentCount) {
        if (students[i]->login(email, password)) {
            cout << "\nLogin successful!\n";
            students[i]->displayInfo();
            studentMenu(students[i]);
            students[i]->logout();
            return;
        }
        i++;
    }
    throw InvalidLoginException();
}

void CampusBiteSystem::studentMenu(Student* student) {
    Order* cart = nullptr;          
    try {
        bool running = true;
        while (running) {
            cout << "\n===== STUDENT MENU =====\n"
                 << " 1. Show full menu\n"
                 << " 2. Show menu by category\n"
                 << " 3. Add item to cart\n"
                 << " 4. View cart\n"
                 << " 5. Checkout and pay\n"
                 << " 6. Track my orders\n"
                 << " 7. Top up wallet\n"
                 << " 0. Logout\n";
            int choice = readInt("Choose: ");

            try {
                if (choice == 1) {
                    student->browseFood(menu);
                } else if (choice == 2) {
                    menu.displayCategories();
                    menu.displayByCategory(readLine("Category: "));
                } else if (choice == 3) {
                    menu.displayMenu();
                    int id = readInt("Item ID: ");
                    int qty = readInt("Quantity: ");
                    FoodItem* item = menu.findItem(id);
                    if (item == nullptr)
                        throw InvalidInputException("Item not found.");
                    if (qty <= 0)
                        throw InvalidInputException("Quantity must be at least 1.");
                    if (cart == nullptr)
                        cart = new Order(nextOrderID, student->getUserID(), student->getName());
                    int i = 0;
                    while (i < qty) {
                        cart->addItem(*item);
                        i++;
                    }
                    cout << qty << " x " << item->getItemName() << " added to cart.\n";
                } else if (choice == 4) {
                    if (cart == nullptr || cart->isEmpty())
                        cout << "Your cart is empty.\n";
                    else
                        cart->display();
                } else if (choice == 5) {
                    checkoutCart(*student, cart);
                    cart = nullptr;     // the order is now saved in orders
                } else if (choice == 6) {
                    showStudentOrders(*student);
                } else if (choice == 7) {
                    double amount = readDouble("Amount to add (OMR): ");
                    student->addBalance(amount);
                    cout << "New wallet balance: " << money(student->getBalance()) << "\n";
                } else if (choice == 0) {
                    running = false;
                } else {
                    cout << "Invalid choice.\n";
                }
            } catch (const CampusBiteException& e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
    } catch (...) {
        delete cart;                
        throw;
    }
    delete cart;                     
}

void CampusBiteSystem::checkoutCart(Student& student, Order* cart) {
    if (cart == nullptr || cart->isEmpty())
        throw InvalidInputException("Your cart is empty.");

    cart->display();
    cout << "Wallet balance: " << money(student.getBalance()) << "\n"
         << "Payment method:  1) Wallet   2) Card\n";
    int method = readInt("Choose: ");

    Payment* payment = nullptr;
    double total = cart->getTotal();
    if (method == 1) {
        payment = new WalletPayment(total);
    } else if (method == 2) {
        string card = readLine("Enter your 16-digit card number: ");
        payment = new CardPayment(total, card);
    } else {
        throw InvalidInputException("Invalid payment method.");
    }

    if (orderCount == 100) {
        delete payment;
        throw InvalidInputException("No space for more orders.");
    }
    cart->processPayment(payment, student);   
    cart->getPayment()->printReceipt();

    orders[orderCount] = cart;
    orderCount++;
    nextOrderID++;
    cout << "Order placed! The admin will prepare it.\n";
}

void CampusBiteSystem::showStudentOrders(const Student& student) const {
    bool found = false;
    int i = 0;
    while (i < orderCount) {
        if (orders[i]->getStudentUserID() == student.getUserID()) {
            orders[i]->display();
            found = true;
        }
        i++;
    }
    if (!found) cout << "You have no orders yet.\n";
}

void CampusBiteSystem::adminMenu() {
    bool running = true;
    while (running) {
        cout << "\n===== ADMIN MENU =====\n"
             << " 1. Show menu\n"
             << " 2. Add food item\n"
             << " 3. Change item price\n"
             << " 4. Set item available / sold out\n"
             << " 5. Delete food item\n"
             << " 6. View all orders\n"
             << " 7. Move an order to the next status\n"
             << " 8. Payments report\n"
             << " 0. Logout\n";
        int choice = readInt("Choose: ");

        try {
            if (choice == 1) {
                menu.displayMenu();
            } else if (choice == 2) {
                string name = readLine("Item name: ");
                double price = readDouble("Price (OMR): ");
                string category = readLine("Category: ");
                FoodItem* item = admin->addFoodItem(menu, name, price, category);
                cout << "Added: ";
                item->displayItem();
            } else if (choice == 3) {
                menu.displayMenu();
                int id = readInt("Item ID: ");
                double price = readDouble("New price (OMR): ");
                admin->updateFoodItem(menu, id, price);
                cout << "Price updated.\n";
            } else if (choice == 4) {
                menu.displayMenu();
                int id = readInt("Item ID: ");
                int state = readInt("1 = available, 0 = sold out: ");
                admin->setItemAvailability(menu, id, state == 1);
                cout << "Availability updated.\n";
            } else if (choice == 5) {
                menu.displayMenu();
                admin->removeFoodItem(menu, readInt("Item ID to delete: "));
                cout << "Item deleted.\n";
            } else if (choice == 6) {
                showAllOrders();
            } else if (choice == 7) {
                showAllOrders();
                Order* order = findOrder(readInt("Order ID: "));
                if (order == nullptr)
                    throw InvalidInputException("Order not found.");
                order->advanceStatus();
                cout << "Order #" << order->getOrderID() << " is now: "
                     << order->getStatus() << "\n";
            } else if (choice == 8) {
                showReport();
            } else if (choice == 0) {
                running = false;
            } else {
                cout << "Invalid choice.\n";
            }
        } catch (const CampusBiteException& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

void CampusBiteSystem::showAllOrders() const {
    if (orderCount == 0) {
        cout << "There are no orders yet.\n";
        return;
    }
    int i = 0;
    while (i < orderCount) {
        orders[i]->display();
        i++;
    }
}

void CampusBiteSystem::showReport() const {
    double revenue = 0;
    int collected = 0;
    cout << "\n===== PAYMENTS REPORT =====\n";
    int i = 0;
    while (i < orderCount) {
        revenue = revenue + orders[i]->getTotal();
        if (orders[i]->getStatus() == "Collected") collected++;
        cout << "Order #" << orders[i]->getOrderID() << "  "
             << orders[i]->getPayment()->getMethodName() << "  "
             << money(orders[i]->getTotal()) << "\n";
        i++;
    }
    cout << "---------------------------\n"
         << "Total orders    : " << orderCount << "\n"
         << "Collected orders: " << collected << "\n"
         << "Total revenue   : " << money(revenue) << "\n";
}

