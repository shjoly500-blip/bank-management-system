#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

class BankAccount {
private:
    string name;
    double balance;

public:
    BankAccount(string accountName, double initialBalance) {
        name = accountName;
        balance = initialBalance;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposit successful.\n";
            saveToFile();
        } else {
            cout << "Amount must be greater than zero.\n";
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Amount must be greater than zero.\n";
        } else if (amount <= balance) {
            balance -= amount;
            cout << "Withdrawal successful.\n";
            saveToFile();
        } else {
            cout << "Insufficient funds.\n";
        }
    }

    void display() const {
        cout << "\nCustomer name: " << name << '\n';
        cout << "Current balance: $" << fixed << setprecision(2)
             << balance << "\n";
    }

    void saveToFile() const {
        ofstream outFile("account.txt");
        if (outFile) {
            outFile << name << '\n' << setprecision(15)
                    << balance << '\n';
        } else {
            cout << "Warning: Could not save account data.\n";
        }
    }
};

int main() {
    string name;
    double initialDeposit = 0.0;
    bool accountLoaded = false;

    // Load the saved account when the program starts.
    ifstream inFile("account.txt");
    if (inFile && getline(inFile, name) &&
        (inFile >> initialDeposit) && initialDeposit >= 0) {
        accountLoaded = true;
        cout << "Existing account data loaded.\n";
    }
    inFile.close();

    // Create a new account if no valid saved account exists.
    if (!accountLoaded) {
        cout << "=== Create Bank Account ===\n";
        cout << "Enter customer name: ";
        getline(cin, name);

        while (name.empty()) {
            cout << "Name cannot be empty. Enter customer name: ";
            getline(cin, name);
        }

        cout << "Enter initial deposit (0 or more): ";
        while (!(cin >> initialDeposit) || initialDeposit < 0) {
            cout << "Invalid amount. Enter 0 or a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    BankAccount account(name, initialDeposit);
    account.saveToFile();

    int choice;
    double amount;

    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Display Balance\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number from 1 to 4.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
            continue;
        }

        switch (choice) {
        case 1:
            cout << "Enter deposit amount: ";
            if (cin >> amount) {
                account.deposit(amount);
            } else {
                cout << "Invalid amount.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            break;

        case 2:
            cout << "Enter withdrawal amount: ";
            if (cin >> amount) {
                account.withdraw(amount);
            } else {
                cout << "Invalid amount.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            break;

        case 3:
            account.display();
            break;

        case 4:
            account.saveToFile();
            cout << "Thank you for using the Bank Management System.\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}
