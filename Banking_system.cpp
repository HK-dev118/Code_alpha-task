#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <sstream>
#include <limits> // for input flushing
using namespace std;

/* ------------------------------
   Transaction Class
--------------------------------- */
class Transaction {
public:
    string type;
    double amount;
    string dateTime;

    Transaction(string t, double amt) {
        type = t;
        amount = amt;

        // Get current date/time
        time_t now = time(0);
        dateTime = ctime(&now);

        // Remove newline at end of ctime result
        if (!dateTime.empty() && dateTime[dateTime.size() - 1] == '\n') {
            dateTime.erase(dateTime.size() - 1);
        }
    }

    void display() const {
        cout << dateTime << " | " << type << " | Amount: " << amount << endl;
    }
};

/* ------------------------------
   Account Class
--------------------------------- */
class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> history;

public:
    Account(int accNum, double initialBalance = 0) {
        accountNumber = accNum;
        balance = initialBalance;
    }

    int getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        balance += amount;
        history.push_back(Transaction("Deposit", amount));
        cout << "Deposit successful!\n";
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient funds!\n";
            return false;
        }
        balance -= amount;
        history.push_back(Transaction("Withdrawal", amount));
        cout << "Withdrawal successful!\n";
        return true;
    }

    bool transfer(Account &toAccount, double amount) {
        if (withdraw(amount)) {
            toAccount.deposit(amount);
            stringstream ss;
            ss << toAccount.getAccountNumber();
            history.push_back(Transaction("Transfer to " + ss.str(), amount));
            cout << "Transfer successful!\n";
            return true;
        }
        return false;
    }

    void displayAccountInfo() const {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: " << balance << endl;
        cout << "Transaction History:\n";
        for (int i = 0; i < (int)history.size(); i++) {
            history[i].display();
        }
    }
};

/* ------------------------------
   Customer Class
--------------------------------- */
class Customer {
private:
    string name;
    int id;
    vector<Account> accounts;

public:
    Customer(string n, int customerId) {
        name = n;
        id = customerId;
    }

    int getId() const { return id; }
    string getName() const { return name; }

    void addAccount(int accNum, double initialBalance = 0) {
        accounts.push_back(Account(accNum, initialBalance));
        cout << "Account created successfully for " << name << "!\n";
    }

    Account* findAccount(int accNum) {
        for (int i = 0; i < (int)accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == accNum) {
                return &accounts[i];
            }
        }
        return NULL;
    }

    void displayCustomerInfo() {
        cout << "Customer ID: " << id << " | Name: " << name << endl;
        if (accounts.empty()) {
            cout << "No accounts for this customer yet.\n";
        }
        for (int i = 0; i < (int)accounts.size(); i++) {
            cout << "-----------------\n";
            accounts[i].displayAccountInfo();
        }
    }
};

/* -------- helper to find customer by id -------- */
Customer* findCustomerById(vector<Customer>& customers, int cid) {
    for (int i = 0; i < (int)customers.size(); i++) {
        if (customers[i].getId() == cid) return &customers[i];
    }
    return NULL;
}

/* ------------------------------
   Main Program - Menu Driven
--------------------------------- */
int main() {
    vector<Customer> customers;
    int choice;

    while (true) {
        cout << "\n==== Banking System Menu ====\n";
        cout << "1. Create Customer\n";
        cout << "2. Add Account to Customer\n";
        cout << "3. Deposit\n";
        cout << "4. Withdraw\n";
        cout << "5. Transfer Funds\n";
        cout << "6. View Customer Info\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            string name;
            int id;
            cout << "Enter customer ID: ";
            cin >> id;
            cout << "Enter customer name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush leftover newline
            getline(cin, name);

            customers.push_back(Customer(name, id));
            cout << "Customer created.\n";
        }
        else if (choice == 2) {
            int custId, accNum;
            double balance;
            cout << "Enter customer ID: ";
            cin >> custId;
            cout << "Enter new account number: ";
            cin >> accNum;
            cout << "Enter initial balance: ";
            cin >> balance;

            Customer* c = findCustomerById(customers, custId);
            if (c != NULL) {
                c->addAccount(accNum, balance);
            } else {
                cout << "Customer ID not found.\n";
            }
        }
        else if (choice == 3) {
            int accNum;
            double amount;
            cout << "Enter account number: ";
            cin >> accNum;
            cout << "Enter deposit amount: ";
            cin >> amount;

            bool done = false;
            for (int i = 0; i < (int)customers.size(); i++) {
                Account* acc = customers[i].findAccount(accNum);
                if (acc) { acc->deposit(amount); done = true; break; }
            }
            if (!done) cout << "Account not found.\n";
        }
        else if (choice == 4) {
            int accNum;
            double amount;
            cout << "Enter account number: ";
            cin >> accNum;
            cout << "Enter withdrawal amount: ";
            cin >> amount;

            bool done = false;
            for (int i = 0; i < (int)customers.size(); i++) {
                Account* acc = customers[i].findAccount(accNum);
                if (acc) { acc->withdraw(amount); done = true; break; }
            }
            if (!done) cout << "Account not found.\n";
        }
        else if (choice == 5) {
            int fromAcc, toAcc;
            double amount;
            cout << "Enter FROM account number: ";
            cin >> fromAcc;
            cout << "Enter TO account number: ";
            cin >> toAcc;
            cout << "Enter transfer amount: ";
            cin >> amount;

            Account *accFrom = NULL, *accTo = NULL;
            for (int i = 0; i < (int)customers.size(); i++) {
                if (!accFrom) accFrom = customers[i].findAccount(fromAcc);
                if (!accTo)   accTo   = customers[i].findAccount(toAcc);
            }
            if (accFrom && accTo) {
                accFrom->transfer(*accTo, amount);
            } else {
                cout << "One or both accounts not found!\n";
            }
        }
        else if (choice == 6) {
            int custId;
            cout << "Enter customer ID: ";
            cin >> custId;
            Customer* c = findCustomerById(customers, custId);
            if (c != NULL) {
                c->displayCustomerInfo();
            } else {
                cout << "Customer not found.\n";
            }
        }
        else {
            cout << "Invalid choice.\n";
        }
    }

    cout << "Thank you for using the banking system!\n";
    return 0;
}

