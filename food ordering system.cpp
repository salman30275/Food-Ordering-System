#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Class for Menu Items
class MenuItem {
private:
    int id;
    string name;
    float price;

public:
    MenuItem(int, string, float);

    int getId() {
        return id;
    }
    string getName() {
        return name;
    }
    float getPrice() {
        return price;
    }

    void display() {
        cout << id << ". " << name << " - " << price << " Tk" << endl;
    }
};

MenuItem::MenuItem(int i, string n, float p) {
    id = i;
    name = n;
    price = p;
}

// Class for Order
class Order {
private:
    int itemIds[50];
    int qty[50];
    int count;
    int tableNo;
    string customerName;

public:
    Order(int, string);

    void addItem(int itemId, int q) {
        itemIds[count] = itemId;
        qty[count] = q;
        count++;
    }

    void showBill(MenuItem menu[], int size) {
        float total = 0;
        ofstream fout("orders.txt", ios::app);

        fout << "NEW ORDER" << endl;
        fout << "Table: " << tableNo << endl;
        fout << "Customer: " << customerName << endl;

        cout << "\nBILL" << endl;
        cout << "Table: " << tableNo << endl;
        cout << "Customer: " << customerName << endl;

        for (int i = 0; i < count; i++) {
            int id = itemIds[i];
            int quantity = qty[i];

            for (int j = 0; j < size; j++) {
                if (menu[j].getId() == id) {
                    float price = menu[j].getPrice() * quantity;
                    cout << menu[j].getName() << " x " << quantity << " = " << price << " Tk" << endl;
                    fout << menu[j].getName() << " x " << quantity << " = " << price << " Tk" << endl;
                    total += price;
                }
            }
        }

        if (total > 500) {
            float discount = total * 0.1;
            total -= discount;
            cout << "Discount Applied: 10% (-" << discount << " Tk)" << endl;
            fout << "Discount Applied: 10% (-" << discount << " Tk)" << endl;
        }

        cout << "Total: " << total << " Tk" << endl;
        fout << "Total: " << total << " Tk" << endl;
        fout << endl;

        fout.close();
    }
};

Order::Order(int t, string name) {
    tableNo = t;
    customerName = name;
    count = 0;
}

// Main Function
int main() {
    MenuItem menu[5] = {
        MenuItem(1, "Burger", 120),
        MenuItem(2, "Pizza", 250),
        MenuItem(3, "Pasta", 180),
        MenuItem(4, "Sandwich", 90),
        MenuItem(5, "Coffee", 70)
    };

    int tableNo;
    string customerName;

    cout << "Welcome to Savor By Salman   " << endl;
    cout << "Enter Table Number: ";
    cin >> tableNo;
    cin.ignore();
    cout << "Enter Customer Name: ";
    getline(cin, customerName);

    Order order(tableNo, customerName);
    int choice, quantity;

    while (true) {
        cout << "\nMenu:" << endl;
        for (int i = 0; i < 5; i++) {
            menu[i].display();
        }

        cout << "Enter Item ID to order (0 to finish): ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter numbers only." << endl;
            continue;
        }

        if (choice == 0) break;
        if (choice < 1 || choice > 5) {
            cout << "Invalid choice. Please select a valid item ID." << endl;
            continue;
        }

        cout << "Enter Quantity: ";
        cin >> quantity;

        if (cin.fail() || quantity <= 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid quantity. Please enter a positive number." << endl;
            continue;
        }

        order.addItem(choice, quantity);
        cout << "Item added successfully!" << endl;
    }

    order.showBill(menu, 5);
    cout << "\nOrder has been saved to 'orders.txt'" << endl;

    return 0;
}

