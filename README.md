# CampusBite - University Food Ordering System (C++)

A console app where students order food from the campus cafeteria and the admin manages the menu and the orders.

## How to build and run
```
make
./campusbite
```
(or: `g++ -std=c++17 -o campusbite *.cpp`)

## Test accounts
| Role    | Email                  | Password |
|---------|------------------------|----------|
| Admin   | admin@campusbite.com   | admin123 |
| Student | student@campusbite.com | 1234     |

New students can also register from the first screen. "Pizza Slice" starts as sold out so you can see the exception.

## Classes
| Class | Job |
|-------|-----|
| `User` (abstract) | Base class: id, name, email, password, login/logout |
| `Student` : `User` | Wallet balance, browse food |
| `Admin` : `User` | Add / edit / delete menu items |
| `FoodItem` | One menu item |
| `Menu` | Owns many `FoodItem*` |
| `OrderItem` | One line in an order (item x quantity) |
| `Order` | Has many `OrderItem` and one `Payment`; has a status |
| `Payment` (abstract) : `WalletPayment`, `CardPayment` | Different ways to pay |
| `CampusBiteSystem` | Controller: has a `Menu`, many `User*`, many `Order*` |
| `Exceptions.h` | `CampusBiteException` and its children |

## Where each OOP concept is used
- **Classes/objects, modular design:** one `.h` + `.cpp` per class
- **Encapsulation:** private/protected data with public getters and setters
- **Constructors/destructors:** `Menu`, `Order` and `CampusBiteSystem` destructors delete their pointers
- **Inheritance:** `User` -> `Student`/`Admin`; `Payment` -> `WalletPayment`/`CardPayment`; exceptions
- **Polymorphism:** `displayInfo()`, `getRole()`, `pay()`, `printReceipt()` are virtual and overridden
- **Composition:** `Order` has `OrderItem`s and a `Payment`; `Menu` has `FoodItem`s; the system has all of them
- **Operator overloading:** `Order::operator+=`, `operator<<` (Order, FoodItem), `FoodItem::operator==`
- **Pointers:** `vector<FoodItem*>`, `vector<User*>`, `vector<Order*>`, `Payment*`, `dynamic_cast`
- **Exception handling:** `InvalidLogin`, `ItemUnavailable`, `InsufficientBalance`, `PaymentFailed`, `InvalidInput`
