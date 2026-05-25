#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <limits>

using namespace std;

// Transaction Class
class Transaction {
public:
    string type;
    double amount;
    string date;
    double balanceAfter;

    Transaction(string t, double a, double b)
        : type(t), amount(a), balanceAfter(b) {
        time_t now = time(0);
        date = string(ctime(&now)).substr(0, 24);
    }
};

// Account Class
class Account {
public:
    int              accountNumber;
    string           owner;
    double           balance;
    vector<Transaction> history;

    Account(int num, string name, double initial)
        : accountNumber(num), owner(name), balance(initial) {
        history.emplace_back("Account Opened", initial, initial);
    }

    void deposit(double amount) {
        if (amount <= 0) { cout << "  Invalid amount!\n"; return; }
        balance += amount;
        history.emplace_back("Deposit", amount, balance);
        cout << "  Deposit successful! New balance: Rs. "
             << fixed << setprecision(2) << balance << "\n";
    }

    void withdraw(double amount) {
        if (amount <= 0)        { cout << "  Invalid amount!\n"; return; }
        if (amount > balance)   { cout << "  Insufficient balance!\n"; return; }
        balance -= amount;
        history.emplace_back("Withdrawal", amount, balance);
        cout << "  Withdrawal successful! New balance: Rs. "
             << fixed << setprecision(2) << balance << "\n";
    }

    void displayInfo() const {
        cout << "\n  ================================\n";
        cout << "  Account No : " << accountNumber << "\n";
        cout << "  Owner      : " << owner << "\n";
        cout << "  Balance    : Rs. " << fixed << setprecision(2) << balance << "\n";
        cout << "  ================================\n";
    }

    void displayHistory() const {
        cout << "\n  -- Transaction History ----------\n";
        cout << "  " << left << setw(15) << "Type"
                             << setw(12) << "Amount"
                             << setw(12) << "Balance"
                             << "Date\n";
        cout << "  " << string(60, '-') << "\n";
        for (const auto& t : history)
            cout << "  " << left << setw(15) << t.type
                                 << setw(12) << fixed << setprecision(2) << t.amount
                                 << setw(12) << t.balanceAfter
                                 << t.date << "\n";
        cout << "  " << string(60, '-') << "\n";
    }
};

// Bank Class
class Bank {
private:
    vector<Account> accounts;
    int nextAccNum = 1001;

    Account* findAccount(int accNum) {
        for (auto& a : accounts)
            if (a.accountNumber == accNum) return &a;
        return nullptr;
    }

public:
    void createAccount() {
        string name;
        double initial;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n  Customer name    : ";
        getline(cin, name);
        cout << "  Initial deposit  : Rs. ";
        cin >> initial;

        if (initial < 0) { cout << "  Invalid amount!\n"; return; }

        accounts.emplace_back(nextAccNum, name, initial);
        cout << "\n  Account created successfully!\n";
        cout << "  Your Account Number: " << nextAccNum << "\n";
        nextAccNum++;
    }

    void depositMoney() {
        int accNum; double amount;
        cout << "\n  Account number: "; cin >> accNum;
        Account* acc = findAccount(accNum);
        if (!acc) { cout << "  Account not found!\n"; return; }
        cout << "  Amount to deposit: Rs. "; cin >> amount;
        acc->deposit(amount);
    }

    void withdrawMoney() {
        int accNum; double amount;
        cout << "\n  Account number: "; cin >> accNum;
        Account* acc = findAccount(accNum);
        if (!acc) { cout << "  Account not found!\n"; return; }
        cout << "  Amount to withdraw: Rs. "; cin >> amount;
        acc->withdraw(amount);
    }

    void transferFunds() {
        int fromAcc, toAcc; double amount;
        cout << "\n  From account number : "; cin >> fromAcc;
        cout << "  To account number   : "; cin >> toAcc;
        cout << "  Amount to transfer  : Rs. "; cin >> amount;

        Account* from = findAccount(fromAcc);
        Account* to   = findAccount(toAcc);

        if (!from || !to) { cout << "  One or both accounts not found!\n"; return; }
        if (amount > from->balance) { cout << "  Insufficient balance!\n"; return; }

        from->balance -= amount;
        from->history.emplace_back("Transfer Out", amount, from->balance);
        to->balance += amount;
        to->history.emplace_back("Transfer In", amount, to->balance);

        cout << "  Transfer successful!\n";
        cout << "  " << from->owner << " new balance: Rs. "
             << fixed << setprecision(2) << from->balance << "\n";
        cout << "  " << to->owner << " new balance: Rs. "
             << fixed << setprecision(2) << to->balance << "\n";
    }

    void viewAccount() {
        int accNum;
        cout << "\n  Account number: "; cin >> accNum;
        Account* acc = findAccount(accNum);
        if (!acc) { cout << "  Account not found!\n"; return; }
        acc->displayInfo();
    }

    void viewHistory() {
        int accNum;
        cout << "\n  Account number: "; cin >> accNum;
        Account* acc = findAccount(accNum);
        if (!acc) { cout << "  Account not found!\n"; return; }
        acc->displayHistory();
    }

    void viewAllAccounts() {
        if (accounts.empty()) { cout << "  No accounts yet.\n"; return; }
        cout << "\n  -- All Accounts -----------------\n";
        for (const auto& a : accounts)
            cout << "  [" << a.accountNumber << "] "
                 << left << setw(20) << a.owner
                 << "Rs. " << fixed << setprecision(2) << a.balance << "\n";
        cout << "  --------------------------------\n";
    }
};

void showMenu() {
    cout << "\n  ==================================\n";
    cout << "          BANKING SYSTEM\n";
    cout << "  ==================================\n";
    cout << "  1. Create Account\n";
    cout << "  2. Deposit Money\n";
    cout << "  3. Withdraw Money\n";
    cout << "  4. Transfer Funds\n";
    cout << "  5. View Account Info\n";
    cout << "  6. View Transaction History\n";
    cout << "  7. View All Accounts\n";
    cout << "  0. Exit\n";
    cout << "  ==================================\n";
    cout << "  Your choice: ";
}

int main() {
    Bank bank;
    int choice;

    cout << "\n  Welcome to the CodeAlpha Banking System!\n";

    do {
        showMenu();
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Enter a valid number: ";
        }
        switch (choice) {
            case 1: bank.createAccount();  break;
            case 2: bank.depositMoney();   break;
            case 3: bank.withdrawMoney();  break;
            case 4: bank.transferFunds();  break;
            case 5: bank.viewAccount();    break;
            case 6: bank.viewHistory();    break;
            case 7: bank.viewAllAccounts(); break;
            case 0: cout << "\n  Goodbye!\n\n"; break;
            default: cout << "  Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}