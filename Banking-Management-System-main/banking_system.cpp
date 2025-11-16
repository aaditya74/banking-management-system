#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <ctime>
#include <sstream>

using namespace std;

// Forward declarations
class Customer;
class Account;
class Transaction;
class BankingSystem;

// Transaction class to record all banking operations
class Transaction {
private:
    string transactionId;
    string accountNumber;
    string type; // "DEPOSIT", "WITHDRAWAL", "TRANSFER_IN", "TRANSFER_OUT"
    double amount;
    string description;
    string timestamp;
    string toAccount; // For transfers

public:
    Transaction(string accNum, string transType, double amt, string desc, string toAcc = "") {
        transactionId = generateId();
        accountNumber = accNum;
        type = transType;
        amount = amt;
        description = desc;
        toAccount = toAcc;
        timestamp = getCurrentTime();
    }

    // Getters
    string getTransactionId() const { return transactionId; }
    string getAccountNumber() const { return accountNumber; }
    string getType() const { return type; }
    double getAmount() const { return amount; }
    string getDescription() const { return description; }
    string getTimestamp() const { return timestamp; }
    string getToAccount() const { return toAccount; }

    // Utility functions
    string generateId() {
        return "TXN" + to_string(time(0)) + to_string(rand() % 1000);
    }

    string getCurrentTime() {
        time_t now = time(0);
        char* timeStr = ctime(&now);
        string result(timeStr);
        result.pop_back(); // Remove newline
        return result;
    }

    // Display transaction details
    void displayTransaction() const {
        cout << "Transaction ID: " << transactionId << endl;
        cout << "Account: " << accountNumber << endl;
        cout << "Type: " << type << endl;
        cout << "Amount: $" << fixed << setprecision(2) << amount << endl;
        cout << "Description: " << description << endl;
        if (!toAccount.empty()) {
            cout << "To Account: " << toAccount << endl;
        }
        cout << "Timestamp: " << timestamp << endl;
        cout << "----------------------------------------" << endl;
    }
};

// Customer class to manage customer information
class Customer {
private:
    string customerId;
    string name;
    string email;
    string phone;
    string address;
    string createdDate;

public:
    Customer() {}
    
    Customer(string n, string e, string p, string addr) {
        customerId = generateCustomerId();
        name = n;
        email = e;
        phone = p;
        address = addr;
        createdDate = getCurrentDate();
    }

    // Getters
    string getCustomerId() const { return customerId; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPhone() const { return phone; }
    string getAddress() const { return address; }
    string getCreatedDate() const { return createdDate; }

    // Setters
    void setCustomerId(string id) { customerId = id; }
    void setName(string n) { name = n; }
    void setEmail(string e) { email = e; }
    void setPhone(string p) { phone = p; }
    void setAddress(string addr) { address = addr; }
    void setCreatedDate(string date) { createdDate = date; }

    string generateCustomerId() {
        return "CUST" + to_string(time(0)) + to_string(rand() % 1000);
    }

    string getCurrentDate() {
        time_t now = time(0);
        char* timeStr = ctime(&now);
        string result(timeStr);
        result.pop_back();
        return result;
    }

    void displayCustomer() const {
        cout << "Customer ID: " << customerId << endl;
        cout << "Name: " << name << endl;
        cout << "Email: " << email << endl;
        cout << "Phone: " << phone << endl;
        cout << "Address: " << address << endl;
        cout << "Created: " << createdDate << endl;
        cout << "----------------------------------------" << endl;
    }
};

// Account class to manage bank accounts
class Account {
private:
    string accountNumber;
    string customerId;
    string accountType; // "SAVINGS", "CHECKING", "BUSINESS"
    double balance;
    string status; // "ACTIVE", "INACTIVE", "CLOSED"
    string createdDate;

public:
    Account() {}
    
    Account(string custId, string accType, double initialDeposit = 0.0) {
        accountNumber = generateAccountNumber();
        customerId = custId;
        accountType = accType;
        balance = initialDeposit;
        status = "ACTIVE";
        createdDate = getCurrentDate();
    }

    // Getters
    string getAccountNumber() const { return accountNumber; }
    string getCustomerId() const { return customerId; }
    string getAccountType() const { return accountType; }
    double getBalance() const { return balance; }
    string getStatus() const { return status; }
    string getCreatedDate() const { return createdDate; }

    // Setters
    void setAccountNumber(string accNum) { accountNumber = accNum; }
    void setCustomerId(string custId) { customerId = custId; }
    void setAccountType(string accType) { accountType = accType; }
    void setBalance(double bal) { balance = bal; }
    void setStatus(string stat) { status = stat; }
    void setCreatedDate(string date) { createdDate = date; }

    // Banking operations
    bool deposit(double amount) {
        if (amount > 0 && status == "ACTIVE") {
            balance += amount;
            return true;
        }
        return false;
    }

    bool withdraw(double amount) {
        if (amount > 0 && amount <= balance && status == "ACTIVE") {
            balance -= amount;
            return true;
        }
        return false;
    }

    string generateAccountNumber() {
        return "ACC" + to_string(time(0)) + to_string(rand() % 10000);
    }

    string getCurrentDate() {
        time_t now = time(0);
        char* timeStr = ctime(&now);
        string result(timeStr);
        result.pop_back();
        return result;
    }

    void displayAccount() const {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Customer ID: " << customerId << endl;
        cout << "Account Type: " << accountType << endl;
        cout << "Balance: $" << fixed << setprecision(2) << balance << endl;
        cout << "Status: " << status << endl;
        cout << "Created: " << createdDate << endl;
        cout << "----------------------------------------" << endl;
    }
};

// Main Banking System class
class BankingSystem {
private:
    vector<Customer> customers;
    vector<Account> accounts;
    vector<Transaction> transactions;
    const string CUSTOMER_FILE = "customers.txt";
    const string ACCOUNT_FILE = "accounts.txt";
    const string TRANSACTION_FILE = "transactions.txt";

public:
    BankingSystem() {
        loadData();
    }

    ~BankingSystem() {
        saveData();
    }

    // Customer Management
    void createCustomer() {
        string name, email, phone, address;
        
        cout << "\n=== CREATE NEW CUSTOMER ===" << endl;
        cout << "Enter customer name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter email: ";
        getline(cin, email);
        cout << "Enter phone: ";
        getline(cin, phone);
        cout << "Enter address: ";
        getline(cin, address);

        Customer newCustomer(name, email, phone, address);
        customers.push_back(newCustomer);
        
        cout << "\nCustomer created successfully!" << endl;
        cout << "Customer ID: " << newCustomer.getCustomerId() << endl;
        saveData();
    }

    void displayAllCustomers() {
        cout << "\n=== ALL CUSTOMERS ===" << endl;
        if (customers.empty()) {
            cout << "No customers found." << endl;
            return;
        }
        
        for (const auto& customer : customers) {
            customer.displayCustomer();
        }
    }

    Customer* findCustomer(string customerId) {
        for (auto& customer : customers) {
            if (customer.getCustomerId() == customerId) {
                return &customer;
            }
        }
        return nullptr;
    }

    // Account Management
    void createAccount() {
        string customerId, accountType;
        double initialDeposit;

        cout << "\n=== CREATE NEW ACCOUNT ===" << endl;
        cout << "Enter customer ID: ";
        cin >> customerId;

        Customer* customer = findCustomer(customerId);
        if (!customer) {
            cout << "Customer not found!" << endl;
            return;
        }

        cout << "Select account type:" << endl;
        cout << "1. SAVINGS" << endl;
        cout << "2. CHECKING" << endl;
        cout << "3. BUSINESS" << endl;
        cout << "Enter choice (1-3): ";
        
        int choice;
        cin >> choice;
        
        switch (choice) {
            case 1: accountType = "SAVINGS"; break;
            case 2: accountType = "CHECKING"; break;
            case 3: accountType = "BUSINESS"; break;
            default: 
                cout << "Invalid choice!" << endl;
                return;
        }

        cout << "Enter initial deposit amount: $";
        cin >> initialDeposit;

        if (initialDeposit < 0) {
            cout << "Initial deposit cannot be negative!" << endl;
            return;
        }

        Account newAccount(customerId, accountType, initialDeposit);
        accounts.push_back(newAccount);

        if (initialDeposit > 0) {
            Transaction transaction(newAccount.getAccountNumber(), "DEPOSIT", initialDeposit, "Initial deposit");
            transactions.push_back(transaction);
        }

        cout << "\nAccount created successfully!" << endl;
        cout << "Account Number: " << newAccount.getAccountNumber() << endl;
        saveData();
    }

    void displayAllAccounts() {
        cout << "\n=== ALL ACCOUNTS ===" << endl;
        if (accounts.empty()) {
            cout << "No accounts found." << endl;
            return;
        }

        for (const auto& account : accounts) {
            account.displayAccount();
            // Display customer name
            Customer* customer = findCustomer(account.getCustomerId());
            if (customer) {
                cout << "Customer Name: " << customer->getName() << endl;
                cout << "----------------------------------------" << endl;
            }
        }
    }

    Account* findAccount(string accountNumber) {
        for (auto& account : accounts) {
            if (account.getAccountNumber() == accountNumber) {
                return &account;
            }
        }
        return nullptr;
    }

    // Transaction Operations
    void depositMoney() {
        string accountNumber;
        double amount;
        string description;

        cout << "\n=== DEPOSIT MONEY ===" << endl;
        cout << "Enter account number: ";
        cin >> accountNumber;

        Account* account = findAccount(accountNumber);
        if (!account) {
            cout << "Account not found!" << endl;
            return;
        }

        if (account->getStatus() != "ACTIVE") {
            cout << "Account is not active!" << endl;
            return;
        }

        cout << "Current balance: $" << fixed << setprecision(2) << account->getBalance() << endl;
        cout << "Enter deposit amount: $";
        cin >> amount;

        if (amount <= 0) {
            cout << "Deposit amount must be positive!" << endl;
            return;
        }

        cout << "Enter description: ";
        cin.ignore();
        getline(cin, description);

        if (account->deposit(amount)) {
            Transaction transaction(accountNumber, "DEPOSIT", amount, description);
            transactions.push_back(transaction);
            
            cout << "\nDeposit successful!" << endl;
            cout << "New balance: $" << fixed << setprecision(2) << account->getBalance() << endl;
            saveData();
        } else {
            cout << "Deposit failed!" << endl;
        }
    }

    void withdrawMoney() {
        string accountNumber;
        double amount;
        string description;

        cout << "\n=== WITHDRAW MONEY ===" << endl;
        cout << "Enter account number: ";
        cin >> accountNumber;

        Account* account = findAccount(accountNumber);
        if (!account) {
            cout << "Account not found!" << endl;
            return;
        }

        if (account->getStatus() != "ACTIVE") {
            cout << "Account is not active!" << endl;
            return;
        }

        cout << "Current balance: $" << fixed << setprecision(2) << account->getBalance() << endl;
        cout << "Enter withdrawal amount: $";
        cin >> amount;

        if (amount <= 0) {
            cout << "Withdrawal amount must be positive!" << endl;
            return;
        }

        if (amount > account->getBalance()) {
            cout << "Insufficient balance!" << endl;
            return;
        }

        cout << "Enter description: ";
        cin.ignore();
        getline(cin, description);

        if (account->withdraw(amount)) {
            Transaction transaction(accountNumber, "WITHDRAWAL", amount, description);
            transactions.push_back(transaction);
            
            cout << "\nWithdrawal successful!" << endl;
            cout << "New balance: $" << fixed << setprecision(2) << account->getBalance() << endl;
            saveData();
        } else {
            cout << "Withdrawal failed!" << endl;
        }
    }

    void transferMoney() {
        string fromAccount, toAccount;
        double amount;
        string description;

        cout << "\n=== TRANSFER MONEY ===" << endl;
        cout << "Enter source account number: ";
        cin >> fromAccount;

        Account* sourceAccount = findAccount(fromAccount);
        if (!sourceAccount) {
            cout << "Source account not found!" << endl;
            return;
        }

        cout << "Enter destination account number: ";
        cin >> toAccount;

        Account* destAccount = findAccount(toAccount);
        if (!destAccount) {
            cout << "Destination account not found!" << endl;
            return;
        }

        if (sourceAccount->getStatus() != "ACTIVE" || destAccount->getStatus() != "ACTIVE") {
            cout << "One or both accounts are not active!" << endl;
            return;
        }

        cout << "Source account balance: $" << fixed << setprecision(2) << sourceAccount->getBalance() << endl;
        cout << "Enter transfer amount: $";
        cin >> amount;

        if (amount <= 0) {
            cout << "Transfer amount must be positive!" << endl;
            return;
        }

        if (amount > sourceAccount->getBalance()) {
            cout << "Insufficient balance in source account!" << endl;
            return;
        }

        cout << "Enter description: ";
        cin.ignore();
        getline(cin, description);

        if (sourceAccount->withdraw(amount) && destAccount->deposit(amount)) {
            Transaction outTransaction(fromAccount, "TRANSFER_OUT", amount, "Transfer to " + toAccount, toAccount);
            Transaction inTransaction(toAccount, "TRANSFER_IN", amount, "Transfer from " + fromAccount, fromAccount);
            
            transactions.push_back(outTransaction);
            transactions.push_back(inTransaction);
            
            cout << "\nTransfer successful!" << endl;
            cout << "Source account new balance: $" << fixed << setprecision(2) << sourceAccount->getBalance() << endl;
            cout << "Destination account new balance: $" << fixed << setprecision(2) << destAccount->getBalance() << endl;
            saveData();
        } else {
            cout << "Transfer failed!" << endl;
        }
    }

    void checkBalance() {
        string accountNumber;

        cout << "\n=== CHECK BALANCE ===" << endl;
        cout << "Enter account number: ";
        cin >> accountNumber;

        Account* account = findAccount(accountNumber);
        if (!account) {
            cout << "Account not found!" << endl;
            return;
        }

        Customer* customer = findCustomer(account->getCustomerId());
        
        cout << "\n=== ACCOUNT DETAILS ===" << endl;
        if (customer) {
            cout << "Customer Name: " << customer->getName() << endl;
        }
        cout << "Account Number: " << account->getAccountNumber() << endl;
        cout << "Account Type: " << account->getAccountType() << endl;
        cout << "Current Balance: $" << fixed << setprecision(2) << account->getBalance() << endl;
        cout << "Account Status: " << account->getStatus() << endl;
    }

    void viewTransactionHistory() {
        string accountNumber;

        cout << "\n=== TRANSACTION HISTORY ===" << endl;
        cout << "Enter account number (or 'ALL' for all transactions): ";
        cin >> accountNumber;

        bool found = false;
        for (const auto& transaction : transactions) {
            if (accountNumber == "ALL" || transaction.getAccountNumber() == accountNumber) {
                transaction.displayTransaction();
                found = true;
            }
        }

        if (!found) {
            cout << "No transactions found." << endl;
        }
    }

    void generateAccountStatement() {
        string accountNumber;

        cout << "\n=== ACCOUNT STATEMENT ===" << endl;
        cout << "Enter account number: ";
        cin >> accountNumber;

        Account* account = findAccount(accountNumber);
        if (!account) {
            cout << "Account not found!" << endl;
            return;
        }

        Customer* customer = findCustomer(account->getCustomerId());

        cout << "\n========================================" << endl;
        cout << "           ACCOUNT STATEMENT            " << endl;
        cout << "========================================" << endl;
        
        if (customer) {
            cout << "Customer: " << customer->getName() << endl;
            cout << "Email: " << customer->getEmail() << endl;
        }
        cout << "Account Number: " << account->getAccountNumber() << endl;
        cout << "Account Type: " << account->getAccountType() << endl;
        cout << "Current Balance: $" << fixed << setprecision(2) << account->getBalance() << endl;
        cout << "========================================" << endl;
        cout << "TRANSACTION HISTORY:" << endl;
        cout << "========================================" << endl;

        bool hasTransactions = false;
        for (const auto& transaction : transactions) {
            if (transaction.getAccountNumber() == accountNumber) {
                transaction.displayTransaction();
                hasTransactions = true;
            }
        }

        if (!hasTransactions) {
            cout << "No transactions found for this account." << endl;
        }
    }

    void displayStatistics() {
        cout << "\n=== BANKING SYSTEM STATISTICS ===" << endl;
        cout << "Total Customers: " << customers.size() << endl;
        cout << "Total Accounts: " << accounts.size() << endl;
        cout << "Total Transactions: " << transactions.size() << endl;

        double totalBalance = 0;
        int activeAccounts = 0;
        int savingsAccounts = 0, checkingAccounts = 0, businessAccounts = 0;

        for (const auto& account : accounts) {
            totalBalance += account.getBalance();
            if (account.getStatus() == "ACTIVE") {
                activeAccounts++;
            }
            if (account.getAccountType() == "SAVINGS") savingsAccounts++;
            else if (account.getAccountType() == "CHECKING") checkingAccounts++;
            else if (account.getAccountType() == "BUSINESS") businessAccounts++;
        }

        cout << "Active Accounts: " << activeAccounts << endl;
        cout << "Total Bank Balance: $" << fixed << setprecision(2) << totalBalance << endl;
        cout << "Savings Accounts: " << savingsAccounts << endl;
        cout << "Checking Accounts: " << checkingAccounts << endl;
        cout << "Business Accounts: " << businessAccounts << endl;

        double totalDeposits = 0, totalWithdrawals = 0, totalTransfers = 0;
        for (const auto& transaction : transactions) {
            if (transaction.getType() == "DEPOSIT") {
                totalDeposits += transaction.getAmount();
            } else if (transaction.getType() == "WITHDRAWAL") {
                totalWithdrawals += transaction.getAmount();
            } else if (transaction.getType() == "TRANSFER_OUT") {
                totalTransfers += transaction.getAmount();
            }
        }

        cout << "Total Deposits: $" << fixed << setprecision(2) << totalDeposits << endl;
        cout << "Total Withdrawals: $" << fixed << setprecision(2) << totalWithdrawals << endl;
        cout << "Total Transfers: $" << fixed << setprecision(2) << totalTransfers << endl;
    }

    // File I/O Operations
    void saveData() {
        // Save customers
        ofstream customerFile(CUSTOMER_FILE);
        for (const auto& customer : customers) {
            customerFile << customer.getCustomerId() << "|"
                        << customer.getName() << "|"
                        << customer.getEmail() << "|"
                        << customer.getPhone() << "|"
                        << customer.getAddress() << "|"
                        << customer.getCreatedDate() << endl;
        }
        customerFile.close();

        // Save accounts
        ofstream accountFile(ACCOUNT_FILE);
        for (const auto& account : accounts) {
            accountFile << account.getAccountNumber() << "|"
                       << account.getCustomerId() << "|"
                       << account.getAccountType() << "|"
                       << account.getBalance() << "|"
                       << account.getStatus() << "|"
                       << account.getCreatedDate() << endl;
        }
        accountFile.close();

        // Save transactions
        ofstream transactionFile(TRANSACTION_FILE);
        for (const auto& transaction : transactions) {
            transactionFile << transaction.getTransactionId() << "|"
                           << transaction.getAccountNumber() << "|"
                           << transaction.getType() << "|"
                           << transaction.getAmount() << "|"
                           << transaction.getDescription() << "|"
                           << transaction.getToAccount() << "|"
                           << transaction.getTimestamp() << endl;
        }
        transactionFile.close();
    }

    void loadData() {
        // Load customers
        ifstream customerFile(CUSTOMER_FILE);
        string line;
        while (getline(customerFile, line)) {
            stringstream ss(line);
            string item;
            vector<string> tokens;
            
            while (getline(ss, item, '|')) {
                tokens.push_back(item);
            }
            
            if (tokens.size() >= 6) {
                Customer customer;
                customer.setCustomerId(tokens[0]);
                customer.setName(tokens[1]);
                customer.setEmail(tokens[2]);
                customer.setPhone(tokens[3]);
                customer.setAddress(tokens[4]);
                customer.setCreatedDate(tokens[5]);
                customers.push_back(customer);
            }
        }
        customerFile.close();

        // Load accounts
        ifstream accountFile(ACCOUNT_FILE);
        while (getline(accountFile, line)) {
            stringstream ss(line);
            string item;
            vector<string> tokens;
            
            while (getline(ss, item, '|')) {
                tokens.push_back(item);
            }
            
            if (tokens.size() >= 6) {
                Account account;
                account.setAccountNumber(tokens[0]);
                account.setCustomerId(tokens[1]);
                account.setAccountType(tokens[2]);
                account.setBalance(stod(tokens[3]));
                account.setStatus(tokens[4]);
                account.setCreatedDate(tokens[5]);
                accounts.push_back(account);
            }
        }
        accountFile.close();

        // Load transactions (implementation similar to above)
        ifstream transactionFile(TRANSACTION_FILE);
        while (getline(transactionFile, line)) {
            stringstream ss(line);
            string item;
            vector<string> tokens;
            
            while (getline(ss, item, '|')) {
                tokens.push_back(item);
            }
            
            if (tokens.size() >= 7) {
                // Create transaction object and add to vector
                // Note: This is a simplified version - you'd need to reconstruct the Transaction object properly
            }
        }
        transactionFile.close();
    }

    // Main menu system
    void displayMenu() {
        cout << "\n========================================" << endl;
        cout << "    BANKING MANAGEMENT SYSTEM" << endl;
        cout << "========================================" << endl;
        cout << "1.  Create Customer" << endl;
        cout << "2.  Create Account" << endl;
        cout << "3.  Deposit Money" << endl;
        cout << "4.  Withdraw Money" << endl;
        cout << "5.  Transfer Money" << endl;
        cout << "6.  Check Balance" << endl;
        cout << "7.  View Transaction History" << endl;
        cout << "8.  Generate Account Statement" << endl;
        cout << "9.  Display All Customers" << endl;
        cout << "10. Display All Accounts" << endl;
        cout << "11. Display Statistics" << endl;
        cout << "12. Exit" << endl;
        cout << "========================================" << endl;
        cout << "Enter your choice (1-12): ";
    }

    void run() {
        int choice;
        
        cout << "Welcome to Banking Management System!" << endl;
        
        while (true) {
            displayMenu();
            cin >> choice;
            
            switch (choice) {
                case 1:
                    createCustomer();
                    break;
                case 2:
                    createAccount();
                    break;
                case 3:
                    depositMoney();
                    break;
                case 4:
                    withdrawMoney();
                    break;
                case 5:
                    transferMoney();
                    break;
                case 6:
                    checkBalance();
                    break;
                case 7:
                    viewTransactionHistory();
                    break;
                case 8:
                    generateAccountStatement();
                    break;
                case 9:
                    displayAllCustomers();
                    break;
                case 10:
                    displayAllAccounts();
                    break;
                case 11:
                    displayStatistics();
                    break;
                case 12:
                    cout << "Thank you for using Banking Management System!" << endl;
                    return;
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
            
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }
    void seedData() {
        if (!customers.empty() || !accounts.empty() || !transactions.empty()) {
            cout << "Seed data skipped: system already contains data.\n";
            return;
        }

        cout << "Seeding sample data...\n";

        // Sample customers
        vector<Customer> sampleCustomers = {
            Customer("Ramesh Sharma", "ramesh.sharma@example.com", "9876543210", "12 Green Park, Delhi"),
            Customer("Anita Verma", "anita.verma@example.com", "9876543211", "45 MG Road, Mumbai"),
            Customer("Rahul Mehta", "rahul.mehta@example.com", "9876543212", "76 BTM Layout, Bangalore"),
            Customer("Priya Kapoor", "priya.kapoor@example.com", "9876543213", "88 Salt Lake, Kolkata"),
            Customer("Sneha Iyer", "sneha.iyer@example.com", "9876543215", "9 Adyar, Chennai"),
            Customer("Arjun Reddy", "arjun.reddy@example.com", "9876543216", "21 Jubilee Hills, Hyderabad"),
            Customer("Kavita Desai", "kavita.desai@example.com", "9876543217", "5 Paldi, Ahmedabad")
        };

        // Add customers
        for (const auto& c : sampleCustomers) {
            customers.push_back(c);
        }

        // Sample accounts for each customer
        for (const auto& cust : customers) {
            string custId = cust.getCustomerId();
            string accType = "SAVINGS";
            double deposit = 10000 + rand() % 40000; // Between 10k - 50k

            if (cust.getName().find("Arjun") != string::npos || cust.getName().find("Rahul") != string::npos)
                accType = "BUSINESS";
            else if (cust.getName().find("Anita") != string::npos || cust.getName().find("Nikhil") != string::npos)
                accType = "CHECKING";

            Account newAccount(custId, accType, deposit);
            accounts.push_back(newAccount);

            // Add initial deposit transaction
            Transaction t(newAccount.getAccountNumber(), "DEPOSIT", deposit, "Initial Deposit");
            transactions.push_back(t);
        }

        // Add a sample transfer
        if (accounts.size() >= 2) {
            Account& from = accounts[0];
            Account& to = accounts[1];
            double transferAmt = 5000;

            if (from.withdraw(transferAmt) && to.deposit(transferAmt)) {
                transactions.push_back(Transaction(from.getAccountNumber(), "TRANSFER_OUT", transferAmt, "Transfer to " + to.getAccountNumber(), to.getAccountNumber()));
                transactions.push_back(Transaction(to.getAccountNumber(), "TRANSFER_IN", transferAmt, "Transfer from " + from.getAccountNumber(), from.getAccountNumber()));
            }
        }

        saveData();
        cout << "Seed data inserted successfully!\n";
    }

};

// Main function
int main() {
    srand(time(0)); // Initialize random seed
    
    BankingSystem bank;
    // Seed data only once
    bank.seedData(); // ⚠️ Remove or comment this out after first run
    
    bank.run();
    
    return 0;
}