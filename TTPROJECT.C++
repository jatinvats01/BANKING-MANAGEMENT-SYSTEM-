#include <iostream>
#include <vector>
using namespace std;

/* -------- BASE CLASS -------- */
class BankAccount {
protected:
    int accNo;
    string name;
    double balance;

public:
    BankAccount(int a, string n, double b) {
        accNo = a;
        name = n;
        balance = b;
    }

    virtual void deposit(double amount) {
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

    virtual void display() {
        cout << "\nAccount No: " << accNo;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    int getAccNo() {
        return accNo;
    }

    double getBalance() {
        return balance;
    }

    virtual ~BankAccount() {}
};

/* -------- SAVINGS ACCOUNT -------- */
class SavingsAccount : public BankAccount {
    double minBalance;

public:
    SavingsAccount(int a, string n, double b)
        : BankAccount(a, n, b) {
        minBalance = 500;
    }

    void withdraw(double amount) override {
        if (balance - amount >= minBalance) {
            balance -= amount;
            cout << "Withdrawn (Savings): " << amount << endl;
        } else {
            cout << "Minimum balance must be 500!\n";
        }
    }
};

/* -------- CHECKING ACCOUNT -------- */
class CheckingAccount : public BankAccount {
    double overdraftLimit;

public:
    CheckingAccount(int a, string n, double b)
        : BankAccount(a, n, b) {
        overdraftLimit = 1000;
    }

    void withdraw(double amount) override {
        if (amount <= balance + overdraftLimit) {
            balance -= amount;
            cout << "Withdrawn (Checking): " << amount << endl;
        } else {
            cout << "Overdraft limit exceeded!\n";
        }
    }
};

/* -------- MAIN -------- */
int main() {
    vector<BankAccount*> accounts;
    int choice;

    do {
        cout << "\n===== BANKING SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Delete Account\n";
        cout << "3. Deposit\n";
        cout << "4. Withdraw\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Check Balance\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int type, accNo;
            string name;
            double balance;

            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Balance: ";
            cin >> balance;

            cout << "1. Savings  2. Checking\n";
            cout << "Select type: ";
            cin >> type;

            if (type == 1)
                accounts.push_back(new SavingsAccount(accNo, name, balance));
            else
                accounts.push_back(new CheckingAccount(accNo, name, balance));

            cout << "Account Created Successfully!\n";
        }

        else if (choice == 2) {
            int accNo;
            cout << "Enter Account No to delete: ";
            cin >> accNo;

            bool found = false;
            for (int i = 0; i < accounts.size(); i++) {
                if (accounts[i]->getAccNo() == accNo) {
                    delete accounts[i];
                    accounts.erase(accounts.begin() + i);
                    cout << "Account Deleted!\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Account not found!\n";
        }

        else if (choice == 3) {
            int accNo;
            double amt;
            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter amount: ";
            cin >> amt;

            for (auto acc : accounts) {
                if (acc->getAccNo() == accNo) {
                    acc->deposit(amt);
                }
            }
        }

        else if (choice == 4) {
            int accNo;
            double amt;
            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter amount: ";
            cin >> amt;

            for (auto acc : accounts) {
                if (acc->getAccNo() == accNo) {
                    acc->withdraw(amt);
                }
            }
        }

        else if (choice == 5) {
            for (auto acc : accounts) {
                acc->display();
            }
        }

        else if (choice == 6) {
            int accNo;
            cout << "Enter Account No: ";
            cin >> accNo;

            bool found = false;
            for (auto acc : accounts) {
                if (acc->getAccNo() == accNo) {
                    cout << "Current Balance: " << acc->getBalance() << endl;
                    found = true;
                }
            }
            if (!found) cout << "Account not found!\n";
        }

    } while (choice != 7);

    return 0;
}