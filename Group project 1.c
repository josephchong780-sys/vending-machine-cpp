#include <iostream>
#include <iomanip>
#include <map>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>
#include <limits> 
using namespace std;

class BreadMachine {
public:
    BreadMachine() {
        products = {
            {1, {"Melon Bun", 3.00}},
            {2, {"Hotdog Bun", 4.50}},
            {3, {"Bagel", 4.00}},
            {4, {"Milk Bun", 3.00}},
            {5, {"Choco Bun", 10.00}},
            {6, {"Cream Bun", 3.50}},
            {7, {"Redbean Bun", 3.20}},
            {8, {"Sour Dough", 7.00}},
            {9, {"Croissant", 5.00}},
            {10, {"Onion Roll", 3.60}}
        };
    }

    void showProducts() {
        cout << "\n===================================\n";
        cout << "                MENU               \n";
        cout << "===================================\n";
        cout << left << setw(5) << "No."
            << setw(20) << "Item"
            << right << setw(10) << "Price (RM)\n";
        cout << "-----------------------------------\n";
        for (const auto& product : products) {
            cout << left << setw(5) << product.first
                << setw(20) << product.second.first
                << right << setw(10) << fixed << setprecision(2) << product.second.second << endl;
        }
        cout << "===================================\n";
    }

    double getTotalPrice(int itemId, int quantity) {
        if (products.find(itemId) != products.end()) {
            return products[itemId].second * quantity;
        }
        return 0;
    }

    void addItemToReceipt(int itemId, int quantity) {
        if (products.find(itemId) != products.end()) {
            double itemTotal = getTotalPrice(itemId, quantity);
            receipt.push_back({ products[itemId].first, quantity, itemTotal });
        }
        else {
            cout << "Error: Invalid item ID. Item not added.\n";
        }
    }

    bool processTransaction() {
        double totalCost = 0.0;
        for (const auto& item : receipt) {
            totalCost += item.totalPrice;
        }

        while (true) {
            cout << "\nTotal amount due: RM" << fixed << setprecision(2) << totalCost << endl;
            double payment;

            cout << "Please insert payment: RM";
            cin >> payment;

            if (cin.fail()) {
                cin.clear(); 
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                cout << "Invalid input. Please enter a valid amount.\n";
                continue;
            }

            if (payment >= totalCost) {
                printReceipt(payment, payment - totalCost);
                saveReceiptToFile(payment, payment - totalCost);
                receipt.clear();
                return true;
            }
            else {
                cout << "Insufficient funds. Retry payment or return to menu? (r for retry, m for menu): ";
                char choice;
                cin >> choice;

                if (choice == 'r' || choice == 'R') {
                    continue;
                }
                else if (choice == 'm' || choice == 'M') {
                    cout << "Returning to the menu. Your cart will be cleared.\n";
                    receipt.clear();
                    return false;
                }
                else {
                    cout << "Invalid choice. Please try again.\n";
                }
            }
        }
    }

private:
    struct ReceiptItem {
        string name;
        int quantity;
        double totalPrice;
    };

    map<int, pair<string, double>> products;
    vector<ReceiptItem> receipt;

    string getCurrentDate() {
        time_t now = time(0);
        tm localTime;
        localtime_s(&localTime, &now);

        char buffer[80];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &localTime);

        return string(buffer);
    }

    void printReceipt(double payment, double change) {
        double totalAmount = 0.0;
        for (const auto& item : receipt) {
            totalAmount += item.totalPrice;
        }

        cout << "\n===================================\n";
        cout << "              RECEIPT              \n";
        cout << "===================================\n";
        cout << "Date: " << getCurrentDate() << "\n";
        cout << "-----------------------------------\n";
        cout << left << setw(5) << "Qty"
            << setw(20) << "Item"
            << right << setw(10) << "Total (RM)\n";
        cout << "-----------------------------------\n";
        for (const auto& item : receipt) {
            cout << left << setw(5) << item.quantity
                << setw(20) << item.name
                << right << setw(10) << fixed << setprecision(2) << item.totalPrice << endl;
        }
        cout << "-----------------------------------\n";
        cout << left << setw(25) << "Total Amount:"
            << right << setw(5) << "RM" << fixed << setprecision(2) << totalAmount << endl;
        cout << left << setw(25) << "Total Paid:"
            << right << setw(5) << "RM" << fixed << setprecision(2) << payment << endl;
        cout << left << setw(25) << "Change:"
            << right << setw(5) << "RM" << fixed << setprecision(2) << change << endl;
        cout << "===================================\n";
        cout << "    Thank you for your purchase!    \n";
        cout << "===================================\n";
    }

    void saveReceiptToFile(double payment, double change) {
        ofstream file("CustomerReceipt.txt");
        if (!file) {
            cerr << "Error: Unable to create receipt file.\n";
            return;
        }

        file << "===================================\n";
        file << "              RECEIPT              \n";
        file << "===================================\n";
        file << "Date: " << getCurrentDate() << "\n";
        file << "-----------------------------------\n";
        file << left << setw(5) << "Qty"
            << setw(20) << "Item"
            << right << setw(10) << "Total (RM)\n";
        file << "-----------------------------------\n";
        for (const auto& item : receipt) {
            file << left << setw(5) << item.quantity
                << setw(20) << item.name
                << right << setw(10) << fixed << setprecision(2) << item.totalPrice << "\n";
        }
        file << "-----------------------------------\n";
        file << left << setw(25) << "Total Paid:"
            << right << setw(5) << "RM" << fixed << setprecision(2) << payment << "\n";
        file << left << setw(25) << "Change:"
            << right << setw(5) << "RM" << fixed << setprecision(2) << change << "\n";
        file << "===================================\n";
        file << "    Thank you for your purchase!    \n";
        file << "===================================\n";

        file.close();
        cout << "Receipt saved to 'CustomerReceipt.txt'.\n";
    }
};

int main() {
    BreadMachine machine;
    char continueShopping;

    do {
        do {
            machine.showProducts();

            int itemId, quantity;
            while (true) {
                cout << "\nEnter the item number you want to purchase: ";
                cin >> itemId;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Please enter a number.\n";
                    continue;
                }

                if (machine.getTotalPrice(itemId, 1) > 0) break;
                cout << "Invalid item number. Please try again.\n";
            }

            while (true) {
                cout << "Enter the quantity: ";
                cin >> quantity;

                if (cin.fail() || quantity <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid quantity. Please enter a positive number.\n";
                    continue;
                }
                break;
            }

            machine.addItemToReceipt(itemId, quantity);

            cout << "Would you like to add more items to your purchase? (y/n): ";
            cin >> continueShopping;

        } while (continueShopping == 'y' || continueShopping == 'Y');

        if (!machine.processTransaction()) {
            cout << "Transaction incomplete. Returning to the menu.\n";
        }
        else {
            cout << "Transaction successful!\n";
        }

        cout << "Would you like to make another purchase? (y/n): ";
        cin >> continueShopping;

    } while (continueShopping == 'y' || continueShopping == 'Y');

    cout << "Thank you for using the BreadMachine. Goodbye!\n";
    return 0;
}