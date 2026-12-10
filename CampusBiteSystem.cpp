#include "CampusBiteSystem.h"
#include "Exceptions.h"
#include "OrderStorage.h"
#include "Payment.h"
#include "Utils.h"

#include <iostream>
#include <stdexcept>

using namespace std;

// ---------- small input helpers (only used in this file) ----------
namespace {

string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line))
        throw runtime_error("Input was closed.");
    return trim(line);
}

int readInt(const string& prompt) {
    while (true) {
        string line = readLine(prompt);
        try {
            size_t used = 0;
            int value = stoi(line, &used);
            if (used == line.size()) return value;
        } catch (const exception&) {}
        cout << "Please enter a whole number.\n";
    }
}

double readDouble(const string& prompt) {
    while (true) {
        string line = readLine(prompt);
        try {
            size_t used = 0;
            double value = stod(line, &used);
            if (used == line.size()) return value;
        } catch (const exception&) {}
        cout << "Please enter a number (example: 1.500).\n";
    }
}

} // namespace

// ---------- constructor / destructor ----------
CampusBiteSystem::CampusBiteSystem() : nextUserID(1), nextOrderID(1) {
    loadSampleData();
}

CampusBiteSystem::~CampusBiteSystem() {
    for (User* user : users)   delete user;    // deleting through User* works because ~User is virtual
    for (Order* order : orders) delete order;
}

void CampusBiteSystem::loadSampleData() {
    users.push_back(new Admin(nextUserID++, "Cafeteria Admin", "admin@campusbite.com",
                              "admin123", "A-001", 2));
    users.push_back(new Student(nextUserID++, "Sample Student", "student@campusbite.com",
                                "1234", "24-0001", 5.000));

    menu.addItem("Burger", 1.500, "Main");
    menu.addItem("Chicken Wrap", 1.200, "Main");
    FoodItem* pizza = menu.addItem("Pizza Slice", 0.800, "Main");
    pizza->setAvailability(false);                 // sold out, to test the exception
    menu.addItem("French Fries", 0.700, "Snacks");
    menu.addItem("Cookie", 0.400, "Snacks");
    menu.addItem("Orange Juice", 0.600, "Drinks");
    menu.addItem("Water", 0.200, "Drinks");
    menu.addItem("Karak Tea", 0.300, "Drinks");
}

bool CampusBiteSystem::emailExists(const string& email) const {
    for (const User* user : users)
        if (user->getEmail() == email) return true;
    return false;
}

Order* CampusBiteSystem::findOrder(int orderID) const {
    for (Order* order : orders)
        if (order->getOrderID() == orderID) return order;
    return nullptr;
}

// ---------- main loop ----------
void CampusBiteSystem::run() {
    bool running = true;
    while (running) {
        cout << "\n=========== CAMPUSBITE ===========\n"
             << " 1. Register as a student\n"
             << " 2. Login\n"
             << " 0. Exit\n";
        int choice = readInt("Choose: ");

        try {
            switch (choice) {
                case 1:
                    registerStudent();
                    break;
                case 2: {
                    User* user = loginUser();
                    cout << "\nLogin successful!\n";
                    user->displayInfo();                 // polymorphism: Student or Admin version
                    if (Student* student = dynamic_cast<Student*>(user))
                        studentMenu(student);
                    else if (Admin* admin = dynamic_cast<Admin*>(user))
                        adminMenu(admin);
                    user->logout();
                    break;
                }
                case 0:
                    running = false;
                    cout << "Goodbye!\n";
                    break;
                default:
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

    users.push_back(new Student(nextUserID++, name, email, password, universityID));
    cout << "Registration successful! You can login now.\n";
}

User* CampusBiteSystem::loginUser() {
    string email = readLine("Email: ");
    string password = readLine("Password: ");
    for (User* user : users)
        if (user->login(email, password)) return user;
    throw InvalidLoginException();
}

// ---------- student side ----------
void CampusBiteSystem::studentMenu(Student* student) {
    Order* cart = nullptr;           // the student's current cart (not paid yet)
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
                switch (choice) {
                    case 1:
                        student->browseFood(menu);
                        break;
                    case 2: {
                        cout << "Categories:";
                        for (const string& c : menu.getCategories()) cout << " [" << c << "]";
                        cout << "\n";
                        menu.displayByCategory(readLine("Category: "));
                        break;
                    }
                    case 3: {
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
                        for (int i = 0; i < qty; i++)
                            *cart += *item;                  // overloaded operator +=
                        cout << qty << " x " << item->getItemName() << " added to cart.\n";
                        break;
                    }
                    case 4:
                        if (cart == nullptr || cart->isEmpty())
                            cout << "Your cart is empty.\n";
                        else
                            cout << *cart;                   // overloaded operator <<
                        break;
                    case 5:
                        checkoutCart(*student, cart);
                        break;
                    case 6:
                        showStudentOrders(*student);
                        break;
                    case 7: {
                        double amount = readDouble("Amount to add (OMR): ");
                        student->addBalance(amount);
                        cout << "New wallet balance: " << money(student->getBalance()) << "\n";
                        break;
                    }
                    case 0:
                        running = false;
                        break;
                    default:
                        cout << "Invalid choice.\n";
                }
            } catch (const CampusBiteException& e) {
                cout << "Error: " << e.what() << "\n";
            }
        }
    } catch (...) {
        delete cart;                 // make sure we do not leak memory if the program stops
        throw;
    }
    delete cart;                     // cart was not paid, so we throw it away (nullptr is fine)
}

void CampusBiteSystem::checkoutCart(Student& student, Order*& cart) {
    if (cart == nullptr || cart->isEmpty())
        throw InvalidInputException("Your cart is empty.");

    cout << *cart;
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

    cart->processPayment(payment, student);   // throws if the payment fails
    cart->getPayment()->printReceipt();

    // save the paid order in orders.txt
    if (!saveOrder(cart->getOrderID(), student.getName(),
                   cart->getTotal(), statusToString(cart->getStatus())))
        cout << "Warning: the order was not saved to the file.\n";

    orders.push_back(cart);                   // the system now owns this order
    cart = nullptr;
    nextOrderID++;
    cout << "Order placed! The admin will prepare it.\n";
}

void CampusBiteSystem::showStudentOrders(const Student& student) const {
    bool found = false;
    for (const Order* order : orders) {
        if (order->getStudentUserID() == student.getUserID()) {
            cout << *order;
            found = true;
        }
    }
    if (!found) cout << "You have no orders yet.\n";
}

// ---------- admin side ----------
void CampusBiteSystem::adminMenu(Admin* admin) {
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
            switch (choice) {
                case 1:
                    menu.displayMenu();
                    break;
                case 2: {
                    string name = readLine("Item name: ");
                    double price = readDouble("Price (OMR): ");
                    string category = readLine("Category: ");
                    FoodItem* item = admin->addFoodItem(menu, name, price, category);
                    cout << "Added: " << *item << "\n";
                    break;
                }
                case 3: {
                    menu.displayMenu();
                    int id = readInt("Item ID: ");
                    double price = readDouble("New price (OMR): ");
                    admin->updateFoodItem(menu, id, price);
                    cout << "Price updated.\n";
                    break;
                }
                case 4: {
                    menu.displayMenu();
                    int id = readInt("Item ID: ");
                    int state = readInt("1 = available, 0 = sold out: ");
                    admin->setItemAvailability(menu, id, state == 1);
                    cout << "Availability updated.\n";
                    break;
                }
                case 5: {
                    menu.displayMenu();
                    admin->removeFoodItem(menu, readInt("Item ID to delete: "));
                    cout << "Item deleted.\n";
                    break;
                }
                case 6:
                    showAllOrders();
                    break;
                case 7: {
                    showAllOrders();
                    Order* order = findOrder(readInt("Order ID: "));
                    if (order == nullptr)
                        throw InvalidInputException("Order not found.");
                    order->advanceStatus();
                    cout << "Order #" << order->getOrderID() << " is now: "
                         << statusToString(order->getStatus()) << "\n";
                    break;
                }
                case 8:
                    showReport();
                    break;
                case 0:
                    running = false;
                    break;
                default:
                    cout << "Invalid choice.\n";
            }
        } catch (const CampusBiteException& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}

void CampusBiteSystem::showAllOrders() const {
    if (orders.empty()) {
        cout << "There are no orders yet.\n";
        return;
    }
    for (const Order* order : orders)
        cout << *order;
}

void CampusBiteSystem::showReport() const {
    double revenue = 0;
    int collected = 0;
    cout << "\n===== PAYMENTS REPORT =====\n";
    for (const Order* order : orders) {
        revenue += order->getTotal();
        if (order->getStatus() == OrderStatus::COLLECTED) collected++;
        cout << "Order #" << order->getOrderID() << "  "
             << order->getPayment()->getMethodName() << "  "
             << money(order->getTotal()) << "\n";
    }
    cout << "---------------------------\n"
         << "Total orders    : " << orders.size() << "\n"
         << "Collected orders: " << collected << "\n"
         << "Total revenue   : " << money(revenue) << "\n";
}
