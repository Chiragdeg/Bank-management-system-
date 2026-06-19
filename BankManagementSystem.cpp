#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

// Account class
class Account {
public:
    int accountNumber;
    string customerName;
    string email;
    string phone;
    string accountType; // Savings, Current, Business
    double balance;
    string createdDate;
    bool isActive;

    Account() : accountNumber(0), balance(0.0), isActive(true) {}
    
    Account(int accNum, string name, string email_val, string phone_val, 
            string accType, double initialBalance, string date)
        : accountNumber(accNum), customerName(name), email(email_val), 
          phone(phone_val), accountType(accType), balance(initialBalance), 
          createdDate(date), isActive(true) {}

    void display() const {
        cout << setw(12) << accountNumber 
             << setw(20) << customerName 
             << setw(25) << email 
             << setw(15) << phone
             << setw(12) << accountType
             << setw(15) << fixed << setprecision(2) << balance
             << setw(12) << createdDate << endl;
    }

    void displayDetailed() const {
        cout << "\n╔════════════════════════════════════════════╗\n";
        cout << "║         ACCOUNT DETAILS                    ║\n";
        cout << "╚════════════════════════════════════════════╝\n";
        cout << "Account Number  : " << accountNumber << endl;
        cout << "Customer Name   : " << customerName << endl;
        cout << "Email           : " << email << endl;
        cout << "Phone           : " << phone << endl;
        cout << "Account Type    : " << accountType << endl;
        cout << "Balance         : Rs. " << fixed << setprecision(2) << balance << endl;
        cout << "Created Date    : " << createdDate << endl;
        cout << "Status          : " << (isActive ? "Active" : "Inactive") << endl;
        cout << "════════════════════════════════════════════\n";
    }
};

// Transaction class
class Transaction {
public:
    int transactionId;
    int accountNumber;
    string transactionType; // Deposit, Withdrawal, Balance Check
    double amount;
    double balanceAfter;
    string transactionDate;
    string transactionTime;

    Transaction() : transactionId(0), accountNumber(0), amount(0.0), balanceAfter(0.0) {}
    
    Transaction(int tid, int accNum, string type, double amt, 
                double balAfter, string date, string time)
        : transactionId(tid), accountNumber(accNum), transactionType(type), 
          amount(amt), balanceAfter(balAfter), transactionDate(date), 
          transactionTime(time) {}

    void display() const {
        cout << setw(12) << transactionId 
             << setw(12) << accountNumber 
             << setw(15) << transactionType 
             << setw(15) << fixed << setprecision(2) << amount
             << setw(15) << balanceAfter
             << setw(12) << transactionDate
             << setw(10) << transactionTime << endl;
    }
};

// Bank Management System class
class BankManagementSystem {
private:
    vector<Account> accounts;
    vector<Transaction> transactions;
    
    const string accountFile = "bank_accounts.txt";
    const string transactionFile = "bank_transactions.txt";
    int nextTransactionId;

public:
    BankManagementSystem() : nextTransactionId(1) {
        loadAllData();
    }

    // ===================== FILE OPERATIONS =====================

    void loadAllData() {
        loadAccountsFromFile();
        loadTransactionsFromFile();
        if (!transactions.empty()) {
            nextTransactionId = transactions.back().transactionId + 1;
        }
    }

    void loadAccountsFromFile() {
        ifstream file(accountFile);
        if (!file.is_open()) return;

        accounts.clear();
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            int accNum;
            string name, email, phone, accType, date;
            double balance;
            bool active;
            size_t pos = 0;

            pos = line.find("|");
            accNum = stoi(line.substr(0, pos));
            line = line.substr(pos + 1);

            pos = line.find("|");
            name = line.substr(0, pos);
            line = line.substr(pos + 1);

            pos = line.find("|");
            email = line.substr(0, pos);
            line = line.substr(pos + 1);

            pos = line.find("|");
            phone = line.substr(0, pos);
            line = line.substr(pos + 1);

            pos = line.find("|");
            accType = line.substr(0, pos);
            line = line.substr(pos + 1);

            pos = line.find("|");
            balance = stod(line.substr(0, pos));
            line = line.substr(pos + 1);

            pos = line.find("|");
            date = line.substr(0, pos);
            line = line.substr(pos + 1);

            active = stoi(line) == 1;

            Account acc(accNum, name, email, phone, accType, balance, date);
            acc.isActive = active;
            accounts.push_back(acc);
        }
        file.close();
    }

    void loadTransactionsFromFile() {
        ifstream file(transactionFile);
        if (!file.is_open()) return;

        transactions.clear();
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            int tid, accNum;
            string type, date, time;
            double amount, balance;
            size_t pos = 0;

            pos = line.find("|");
            tid = stoi(line.substr(0, pos));
            line = line.substr(pos + 1);

            pos = line.find("|");
            accNum = stoi(line.substr(0, pos));
            line = line.substr(pos + 1);

            pos = line.find("|");
            type = line.substr(0, pos);
            line = line.substr(pos + 1);

            pos = line.find("|");
            amount = stod(line.substr(0, pos));
            line = line.substr(pos + 1);

            pos = line.find("|");
            balance = stod(line.substr(0, pos));
            line = line.substr(pos + 1);

            pos = line.find("|");
            date = line.substr(0, pos);
            line = line.substr(pos + 1);

            time = line;

            transactions.push_back(Transaction(tid, accNum, type, amount, balance, date, time));
        }
        file.close();
    }

    void saveAccountsToFile() {
        ofstream file(accountFile);
        if (!file.is_open()) return;

        for (const auto& acc : accounts) {
            file << acc.accountNumber << "|"
                 << acc.customerName << "|"
                 << acc.email << "|"
                 << acc.phone << "|"
                 << acc.accountType << "|"
                 << fixed << setprecision(2) << acc.balance << "|"
                 << acc.createdDate << "|"
                 << (acc.isActive ? 1 : 0) << "\n";
        }
        file.close();
    }

    void saveTransactionsToFile() {
        ofstream file(transactionFile);
        if (!file.is_open()) return;

        for (const auto& trans : transactions) {
            file << trans.transactionId << "|"
                 << trans.accountNumber << "|"
                 << trans.transactionType << "|"
                 << fixed << setprecision(2) << trans.amount << "|"
                 << trans.balanceAfter << "|"
                 << trans.transactionDate << "|"
                 << trans.transactionTime << "\n";
        }
        file.close();
    }

    string getCurrentDate() {
        time_t now = time(0);
        tm* timeinfo = localtime(&now);
        char buffer[11];
        strftime(buffer, sizeof(buffer), "%d/%m/%Y", timeinfo);
        return string(buffer);
    }

    string getCurrentTime() {
        time_t now = time(0);
        tm* timeinfo = localtime(&now);
        char buffer[9];
        strftime(buffer, sizeof(buffer), "%H:%M:%S", timeinfo);
        return string(buffer);
    }

    // ===================== ACCOUNT OPERATIONS =====================

    void createAccount() {
        cout << "\n╔════════════════════════════════════════════╗\n";
        cout << "║     NEW ACCOUNT CREATION                   ║\n";
        cout << "╚════════════════════════════════════════════╝\n";

        int accNum;
        string name, email, phone, accType;
        double initialBalance;

        cout << "Account Number enter karo: ";
        cin >> accNum;
        cin.ignore();

        // Check if account already exists
        for (const auto& acc : accounts) {
            if (acc.accountNumber == accNum) {
                cout << "ERROR: Ye account number pehle se exist karta h!\n";
                return;
            }
        }

        cout << "Customer Name enter karo: ";
        getline(cin, name);

        cout << "Email enter karo: ";
        getline(cin, email);

        cout << "Phone enter karo: ";
        getline(cin, phone);

        cout << "Account Type (Savings/Current/Business): ";
        getline(cin, accType);

        cout << "Initial Balance (minimum 1000): ";
        cin >> initialBalance;
        cin.ignore();

        if (initialBalance < 1000) {
            cout << "ERROR: Initial balance kam se kam 1000 honi chahiye!\n";
            return;
        }

        string date = getCurrentDate();
        Account newAcc(accNum, name, email, phone, accType, initialBalance, date);
        accounts.push_back(newAcc);

        // Record transaction
        recordTransaction(accNum, "Initial Deposit", initialBalance, initialBalance);

        saveAccountsToFile();
        saveTransactionsToFile();
        cout << "\n✓ Account successfully create ho gaya!\n";
        cout << "Account Number: " << accNum << endl;
    }

    Account* findAccount(int accNum) {
        for (auto& acc : accounts) {
            if (acc.accountNumber == accNum) {
                return &acc;
            }
        }
        return nullptr;
    }

    void displayAllAccounts() const {
        cout << "\n";
        cout << "═════════════════════════════════════════════════════════════════════════════════════════════════\n";
        cout << setw(12) << "Acc No" 
             << setw(20) << "Customer Name" 
             << setw(25) << "Email" 
             << setw(15) << "Phone"
             << setw(12) << "Type"
             << setw(15) << "Balance"
             << setw(12) << "Date Created" << endl;
        cout << "═════════════════════════════════════════════════════════════════════════════════════════════════\n";

        if (accounts.empty()) {
            cout << "Koi account nahi h!\n";
        } else {
            for (const auto& acc : accounts) {
                if (acc.isActive) {
                    acc.display();
                }
            }
        }
        cout << "═════════════════════════════════════════════════════════════════════════════════════════════════\n";
    }

    // ===================== DEPOSIT OPERATION =====================

    void deposit() {
        cout << "\n╔════════════════════════════════════════════╗\n";
        cout << "║           DEPOSIT MONEY                    ║\n";
        cout << "╚════════════════════════════════════════════╝\n";

        int accNum;
        double amount;

        cout << "Account Number enter karo: ";
        cin >> accNum;

        Account* acc = findAccount(accNum);
        if (!acc) {
            cout << "ERROR: Account nahi mila!\n";
            return;
        }

        if (!acc->isActive) {
            cout << "ERROR: Account inactive h!\n";
            return;
        }

        cout << "Current Balance: Rs. " << fixed << setprecision(2) << acc->balance << endl;
        cout << "Deposit amount enter karo: ";
        cin >> amount;
        cin.ignore();

        if (amount <= 0) {
            cout << "ERROR: Amount positive hona chahiye!\n";
            return;
        }

        acc->balance += amount;

        recordTransaction(accNum, "Deposit", amount, acc->balance);
        saveAccountsToFile();
        saveTransactionsToFile();

        cout << "\n✓ Deposit successful!\n";
        cout << "Amount Deposited: Rs. " << fixed << setprecision(2) << amount << endl;
        cout << "New Balance: Rs. " << fixed << setprecision(2) << acc->balance << endl;
    }

    // ===================== WITHDRAWAL OPERATION =====================

    void withdrawal() {
        cout << "\n╔════════════════════════════════════════════╗\n";
        cout << "║           WITHDRAW MONEY                   ║\n";
        cout << "╚════════════════════════════════════════════╝\n";

        int accNum;
        double amount;

        cout << "Account Number enter karo: ";
        cin >> accNum;

        Account* acc = findAccount(accNum);
        if (!acc) {
            cout << "ERROR: Account nahi mila!\n";
            return;
        }

        if (!acc->isActive) {
            cout << "ERROR: Account inactive h!\n";
            return;
        }

        cout << "Current Balance: Rs. " << fixed << setprecision(2) << acc->balance << endl;
        cout << "Withdrawal amount enter karo: ";
        cin >> amount;
        cin.ignore();

        if (amount <= 0) {
            cout << "ERROR: Amount positive hona chahiye!\n";
            return;
        }

        if (amount > acc->balance) {
            cout << "ERROR: Insufficient balance! Account mein itna paise nahi h.\n";
            return;
        }

        // Check minimum balance (500 maintain karna padta h)
        if ((acc->balance - amount) < 500 && acc->accountType == "Savings") {
            cout << "ERROR: Savings account mein minimum Rs. 500 balance maintain karna padta h!\n";
            return;
        }

        acc->balance -= amount;

        recordTransaction(accNum, "Withdrawal", amount, acc->balance);
        saveAccountsToFile();
        saveTransactionsToFile();

        cout << "\n✓ Withdrawal successful!\n";
        cout << "Amount Withdrawn: Rs. " << fixed << setprecision(2) << amount << endl;
        cout << "New Balance: Rs. " << fixed << setprecision(2) << acc->balance << endl;
    }

    // ===================== BALANCE CHECK OPERATION =====================

    void checkBalance() {
        cout << "\n╔════════════════════════════════════════════╗\n";
        cout << "║           CHECK BALANCE                    ║\n";
        cout << "╚════════════════════════════════════════════╝\n";

        int accNum;
        cout << "Account Number enter karo: ";
        cin >> accNum;
        cin.ignore();

        Account* acc = findAccount(accNum);
        if (!acc) {
            cout << "ERROR: Account nahi mila!\n";
            return;
        }

        if (!acc->isActive) {
            cout << "ERROR: Account inactive h!\n";
            return;
        }

        acc->displayDetailed();
        recordTransaction(accNum, "Balance Check", 0, acc->balance);
        saveTransactionsToFile();
    }

    // ===================== TRANSACTION RECORDING =====================

    void recordTransaction(int accNum, string type, double amount, double balanceAfter) {
        string date = getCurrentDate();
        string time = getCurrentTime();
        Transaction trans(nextTransactionId++, accNum, type, amount, balanceAfter, date, time);
        transactions.push_back(trans);
    }

    void displayTransactionHistory() {
        cout << "\n╔════════════════════════════════════════════╗\n";
        cout << "║     TRANSACTION HISTORY SEARCH             ║\n";
        cout << "╚════════════════════════════════════════════╝\n";

        int accNum;
        cout << "Account Number enter karo: ";
        cin >> accNum;
        cin.ignore();

        Account* acc = findAccount(accNum);
        if (!acc) {
            cout << "ERROR: Account nahi mila!\n";
            return;
        }

        cout << "\nTransactions for Account: " << accNum << " (" << acc->customerName << ")\n";
        cout << "═════════════════════════════════════════════════════════════════════════════════════\n";
        cout << setw(12) << "Trans ID"
             << setw(12) << "Acc No"
             << setw(15) << "Type"
             << setw(15) << "Amount"
             << setw(15) << "Balance"
             << setw(12) << "Date"
             << setw(10) << "Time" << endl;
        cout << "═════════════════════════════════════════════════════════════════════════════════════\n";

        bool found = false;
        for (const auto& trans : transactions) {
            if (trans.accountNumber == accNum) {
                trans.display();
                found = true;
            }
        }

        if (!found) {
            cout << "Koi transaction nahi h iss account ke liye!\n";
        }
        cout << "═════════════════════════════════════════════════════════════════════════════════════\n";
    }

    void displayAllTransactions() const {
        cout << "\n";
        cout << "═════════════════════════════════════════════════════════════════════════════════════\n";
        cout << setw(12) << "Trans ID"
             << setw(12) << "Acc No"
             << setw(15) << "Type"
             << setw(15) << "Amount"
             << setw(15) << "Balance"
             << setw(12) << "Date"
             << setw(10) << "Time" << endl;
        cout << "═════════════════════════════════════════════════════════════════════════════════════\n";

        if (transactions.empty()) {
            cout << "Koi transaction nahi h!\n";
        } else {
            for (const auto& trans : transactions) {
                trans.display();
            }
        }
        cout << "═════════════════════════════════════════════════════════════════════════════════════\n";
    }

    // ===================== ACCOUNT CLOSURE =====================

    void closeAccount() {
        cout << "\n╔════════════════════════════════════════════╗\n";
        cout << "║        CLOSE ACCOUNT                       ║\n";
        cout << "╚════════════════════════════════════════════╝\n";

        int accNum;
        cout << "Account Number enter karo: ";
        cin >> accNum;
        cin.ignore();

        Account* acc = findAccount(accNum);
        if (!acc) {
            cout << "ERROR: Account nahi mila!\n";
            return;
        }

        cout << "Account holder name: " << acc->customerName << endl;
        cout << "Current balance: Rs. " << fixed << setprecision(2) << acc->balance << endl;

        if (acc->balance > 0) {
            cout << "ERROR: Pehle sab balance withdraw kar lo!\n";
            return;
        }

        cout << "Are you sure you want to close this account? (y/n): ";
        char choice;
        cin >> choice;

        if (choice == 'y' || choice == 'Y') {
            acc->isActive = false;
            saveAccountsToFile();
            cout << "✓ Account successfully closed!\n";
        } else {
            cout << "Operation cancelled!\n";
        }
    }

    // ===================== MENU =====================

    void displayMenu() {
        while (true) {
            cout << "\n╔══════════════════════════════════════════════════╗\n";
            cout << "║     BANK MANAGEMENT SYSTEM - MAIN MENU            ║\n";
            cout << "╠══════════════════════════════════════════════════╣\n";
            cout << "║  ACCOUNT MANAGEMENT:                             ║\n";
            cout << "║  1. Create New Account                           ║\n";
            cout << "║  2. Display All Accounts                         ║\n";
            cout << "║  3. Close Account                                ║\n";
            cout << "║                                                  ║\n";
            cout << "║  BANKING OPERATIONS:                             ║\n";
            cout << "║  4. Deposit Money                                ║\n";
            cout << "║  5. Withdraw Money                               ║\n";
            cout << "║  6. Check Balance                                ║\n";
            cout << "║                                                  ║\n";
            cout << "║  TRANSACTION HISTORY:                            ║\n";
            cout << "║  7. View Account Transactions                    ║\n";
            cout << "║  8. View All Transactions                        ║\n";
            cout << "║                                                  ║\n";
            cout << "║  9. Exit                                         ║\n";
            cout << "╚══════════════════════════════════════════════════╝\n";

            cout << "Choose option (1-9): ";
            int choice;
            cin >> choice;
            cin.ignore();

            switch (choice) {
                case 1:
                    createAccount();
                    break;
                case 2:
                    displayAllAccounts();
                    break;
                case 3:
                    closeAccount();
                    break;
                case 4:
                    deposit();
                    break;
                case 5:
                    withdrawal();
                    break;
                case 6:
                    checkBalance();
                    break;
                case 7:
                    displayTransactionHistory();
                    break;
                case 8:
                    displayAllTransactions();
                    break;
                case 9:
                    cout << "\nThank you for using Bank Management System! Bye bye! 👋\n";
                    return;
                default:
                    cout << "ERROR: Wrong choice! 1-9 ke beech select karo!\n";
            }
        }
    }
};

// Main function
int main() {
    cout << "\n╔══════════════════════════════════════════════════╗\n";
    cout << "║   WELCOME TO BANK MANAGEMENT SYSTEM              ║\n";
    cout << "║   Internship Project                             ║\n";
    cout << "║   Secure Banking Operations                      ║\n";
    cout << "╚══════════════════════════════════════════════════╝\n";

    BankManagementSystem bank;
    bank.displayMenu();

    return 0;
}
