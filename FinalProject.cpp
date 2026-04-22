#include <iostream>
using namespace std;

// ================= BASE CLASS =================
class Account {
protected:
    string name;
    int accountNumber;
    double balance;

public:
    Account() {
        name = "";
        accountNumber = 0;
        balance = 0;
    }

    void createAccount() {
        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Account Number: ";
        cin >> accountNumber;

        cout << "Enter Initial Balance (no commas): ";
        cin >> balance;
    }

    void deposit(double amount) {
        balance += amount;
        cout << "Deposited: " << amount << endl;
    }

    virtual void withdraw(double amount) {
        if (amount <= balance) {
            balance -= amount;
            cout << "Withdrawn: " << amount << endl;
        } else {
            cout << "Insufficient balance!\n";
        }
    }

    void display() {
        cout << "\n--- Account Details ---\n";
        cout << "Name: " << name << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: " << balance << endl;
    }

    int getAccountNumber() {
        return accountNumber;
    }

    virtual ~Account() {}
};

// ================= SAVINGS =================
class SavingsAccount : public Account {
    double minBalance;

public:
    void createAccount() {
        Account::createAccount();
        cout << "Enter Minimum Balance: ";
        cin >> minBalance;
    }

    void withdraw(double amount) {
        if (balance - amount >= minBalance) {
            balance -= amount;
            cout << "Savings Withdrawn: " << amount << endl;
        } else {
            cout << "Minimum balance must be maintained!\n";
        }
    }
};

// ================= CURRENT =================
class CurrentAccount : public Account {
    double overdraftLimit;

public:
    void createAccount() {
        Account::createAccount();
        cout << "Enter Overdraft Limit: ";
        cin >> overdraftLimit;
    }

    void withdraw(double amount) {
        if (balance - amount >= -overdraftLimit) {
            balance -= amount;
            cout << "Current Withdrawn: " << amount << endl;
        } else {
            cout << "Overdraft limit exceeded!\n";
        }
    }
};

// ================= STAFF =================
class Staff {
    string username;
    string password;

public:
    Staff(string u, string p) {
        username = u;
        password = p;
    }

    bool login() {
        string u, p;
        cout << "Enter Username: ";
        cin >> u;
        cout << "Enter Password: ";
        cin >> p;

        if (u == username && p == password) {
            cout << "Login successful!\n";
            return true;
        } else {
            cout << "Invalid login!\n";
            return false;
        }
    }
};

// ================= MAIN =================
int main() {
    Staff staff("admin", "1234");

    if (!staff.login()) return 0;

    Account* acc = NULL;
    int choice;
    double amount;
    int accNum;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Create Savings Account\n";
        cout << "2. Create Current Account\n";
        cout << "3. Deposit\n";
        cout << "4. Withdraw\n";
        cout << "5. Display Account\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            delete acc;
            acc = new SavingsAccount();
            acc->createAccount();
            break;

        case 2:
            delete acc;
            acc = new CurrentAccount();
            acc->createAccount();
            break;

        case 3:
            if (acc == NULL) {
                cout << "Create account first!\n";
            } else {
                cout << "Enter Account Number: ";
                cin >> accNum;

                if (accNum == acc->getAccountNumber()) {
                    cout << "Enter amount: ";
                    cin >> amount;
                    acc->deposit(amount);
                } else {
                    cout << "Account not found!\n";
                }
            }
            break;

        case 4:
            if (acc == NULL) {
                cout << "Create account first!\n";
            } else {
                cout << "Enter Account Number: ";
                cin >> accNum;

                if (accNum == acc->getAccountNumber()) {
                    cout << "Enter amount: ";
                    cin >> amount;
                    acc->withdraw(amount);
                } else {
                    cout << "Account not found!\n";
                }
            }
            break;

        case 5:
            if (acc == NULL) {
                cout << "No account available!\n";
            } else {
                cout << "Enter Account Number: ";
                cin >> accNum;

                if (accNum == acc->getAccountNumber()) {
                    acc->display();
                } else {
                    cout << "Account not found!\n";
                }
            }
            break;

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    delete acc;
    return 0;
}