#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <cstdlib>   // for system()
#include <limits>    // for numeric_limits
using namespace std;

void Red()      {   cout << "\033[31m";   }
void Green()    {   cout << "\033[32m";   }
void Yellow()   {   cout << "\033[33m";   }
void Blue()     {   cout << "\033[34m";   }
void Magenta()  {   cout << "\033[35m";   }
void Cyan()     {   cout << "\033[36m";   }
void White()    {   cout << "\033[37m";   }
void Reset()    {   cout << "\033[0m";    }

// portable screen clear
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    // Use ANSI to clear; fallback to system("clear") for Unix-like OS
    // Many terminals support the ANSI escape sequence.
    cout << "\033[2J\033[H";
#endif
}

class bankAccount {
private:
    string bankName = "DJBOI";  // DJBOI -> D J Bank Of India
    int bankCode;
    string accountHolderName;
    string accountNumber;
    string accountPassword;
    string addharNumber;
    string email;
    string phoneNumber;
    double balance;
    vector<string> transactionHistory;
public:
    void savetoFile();
    void loadFromFile();
    void mainMenu();
    void createAccount();
    void loginBankAccount();
    void depositMoney();
    void withdrawMoney();
    void checkBalance();
    void accountDetails();
    void allTransactionHistory();
};

void bankAccount::savetoFile() {
    ofstream file(accountNumber + ".txt");
    if (file.is_open()) {
        file << accountHolderName << endl;
        file << accountNumber << endl;
        file << accountPassword << endl;
        file << addharNumber << endl;
        file << email << endl;
        file << phoneNumber << endl;
        file << balance << endl;
        for (auto &transaction : transactionHistory) file << transaction << endl;
        file.close();
    } else {
        cout << "Error opening file!" << endl;
    }
}

void bankAccount::loadFromFile() {
    transactionHistory.clear();
    ifstream file(accountNumber + ".txt");
    if (file.is_open()) {
        getline(file, accountHolderName);
        getline(file, accountNumber);
        getline(file, accountPassword);
        getline(file, addharNumber);
        getline(file, email);
        getline(file, phoneNumber);
        file >> balance;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        string transaction;
        while (getline(file, transaction)) {
            if (!transaction.empty())
                transactionHistory.push_back(transaction);
        }
        file.close();
    } else {
        cout << "Error opening file!" << endl;
    }
}

void bankAccount::mainMenu() {
    int choice = -1;
    string line;
    do {
        cout << "----------------------------------" << endl;
        cout << " Enter 1 for Deposit Money " << endl;
        cout << " Enter 2 for Withdraw Money " << endl;
        cout << " Enter 3 for Check Balance " << endl;
        cout << " Enter 4 for Account Details " << endl;
        cout << " Enter 5 for All Transaction History " << endl;
        cout << " Enter 6 for Logout " << endl;
        cout << "----------------------------------" << endl;
        cout << " Enter your choice: ";

        if (!getline(cin, line)) { // EOF or error
            cout << "\nInput error. Logging out." << endl;
            break;
        }

        try {
            choice = stoi(line);
        } catch (...) {
            cout << "Invalid input. Please enter a number between 1 and 6." << endl;
            continue;
        }

        clearScreen();

        switch (choice) {
        case 1:
            depositMoney();
            break;
        case 2:
            withdrawMoney();
            break;
        case 3:
            checkBalance();
            break;
        case 4:
            accountDetails();
            break;
        case 5:
            allTransactionHistory();
            break;
        case 6:
            cout << "Logging out...!" << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 6);
}

void bankAccount::createAccount() {
    Green();
    cout << "     Create Account    " << endl;
    cout << "-----------------------" << endl;
    cout << "Enter Your Full Name   : ";
    getline(cin, accountHolderName);
    cout << "Enter Email Id         : ";
    getline(cin, email);
    cout << "Enter Phone Number     : ";
    getline(cin, phoneNumber);
    cout << "Enter Addhar Number    : ";
    getline(cin, addharNumber);
    cout << "Enter Account Password : ";
    getline(cin, accountPassword);
    cout << "-----------------------" << endl;
    Reset();

    balance = 500.0;

    // store and update bank code in a dedicated file for this bank
    ifstream file("DJ-Bank-Of-India.txt");
    if (file.is_open()) {
        file >> bankCode;
        file.close();
        ofstream output("DJ-Bank-Of-India.txt");
        if (output.is_open()) {
            output << bankCode + 1;
            output.close();
        } else {
            cout << "Error opening file to update bank code!" << endl;
        }
    } else {
        // If file does not exist, create it and start bankCode from 101
        ofstream output("DJ-Bank-Of-India.txt");
        if (output.is_open()) {
            bankCode = 101;
            output << bankCode + 1; // next available
            output.close();
        } else {
            cout << "Error opening file to initialize bank code!" << endl;
        }
    }

    accountNumber = bankName + to_string(bankCode);
    transactionHistory.clear();
    transactionHistory.push_back("Deposit :- " + to_string(balance));
    Yellow();

    cout << "Account Created Successfully!" << endl;
    cout << "Account Number   : " << accountNumber << endl;
    cout << "Account Password : " << accountPassword << endl;
    cout << "Minimum Balance  : 500.0" << endl;
    cout << "-----------------------" << endl;

    Reset();
    savetoFile();
}

void bankAccount::loginBankAccount() {
    string enteredAccountNumber;
    string enteredPassword;
    Blue();

    cout << "     Login Account     " << endl;
    cout << "-----------------------" << endl;
    cout << "Enter Account Number   : ";
    if (!getline(cin, enteredAccountNumber)) return;
    accountNumber = enteredAccountNumber;

    ifstream file(enteredAccountNumber + ".txt");
    if (file.is_open()) {
        loadFromFile();

        cout << "Enter Account Password : ";
        if (!getline(cin, enteredPassword)) return;

        if (accountPassword == enteredPassword) {
            cout << "Login Successful!" << endl;
            mainMenu();
        } else {
            cout << "Invalid Password!" << endl;
        }
        file.close();
    } else {
        cout << "Account not found!" << endl;
    }
}

void bankAccount::depositMoney() {
    double amount = 0.0;
    string line;
    cout << "Enter Amount to Deposit : ";
    if (!getline(cin, line)) return;
    try {
        amount = stod(line);
    } catch (...) {
        cout << "Invalid Amount!" << endl;
        return;
    }

    if (amount > 0) {
        balance += amount;
        transactionHistory.push_back("Deposit  :- " + to_string(amount));
        ofstream file(accountNumber + ".txt", ios::app);

        if (file.is_open()) {
            cout << "Deposit Successful!" << endl;
            cout << "New Balance: " << balance << endl;
            file << "Deposit  :- " << amount << "\n";
            file.close();
        } else {
            cout << "Deposit Not Successful!" << endl;
        }
    } else {
        cout << "Invalid Amount!" << endl;
    }
}

void bankAccount::withdrawMoney() {
    double amount = 0.0;
    string line;
    cout << "Enter Amount to Withdraw : ";
    if (!getline(cin, line)) return;
    try {
        amount = stod(line);
    } catch (...) {
        cout << "Invalid Amount!" << endl;
        return;
    }

    if (amount > 0 && amount <= balance) {
        balance -= amount;
        transactionHistory.push_back("Withdraw :- " + to_string(amount));
        ofstream file(accountNumber + ".txt", ios::app);
        if (file.is_open()) {
            cout << "Withdraw Successful!" << endl;
            cout << "New Balance: " << balance << endl;
            file << "Withdraw :- " << amount << "\n";
            file.close();
        } else {
            cout << "Withdraw Not Successful!" << endl;
        }
    } else {
        cout << "Invalid Amount!" << endl;
    }
}

void bankAccount::checkBalance() {
    cout << "Current Balance : " << balance << endl;
    cout << "-----------------------" << endl;
}

void bankAccount::accountDetails() {
    Magenta();
    cout << "|------------------------------|" << endl;
    cout << "|     D J Bank Of India        |" << endl;
    cout << "|------------------------------|" << endl;
    Blue();

    cout << "Account Holder Name : " << accountHolderName << endl;
    cout << "Account Number      : " << accountNumber << endl;
    cout << "Addhar Number       : " << addharNumber << endl;
    cout << "Email Id            : " << email << endl;
    cout << "Phone Number        : " << phoneNumber << endl;
    cout << "Current Balance     : " << balance << endl;
    cout << "-------------------------------" << endl;
    Reset();
}

void bankAccount::allTransactionHistory() {
    cout << " Transaction History :- " << endl;
    Yellow();
    cout << "-------------------------------" << endl;
    cout << "Account Holder Name : " << accountHolderName << endl;
    cout << "Account Number      : " << accountNumber << endl;

    for (const auto &transaction : transactionHistory) cout << transaction << endl;
    cout << "-------------------------------" << endl;
    Reset();
}

int main() {
    bankAccount account;
    string line;
    int choice = -1;

    do {
        cout << " Welcome to D J Bank Of India" << endl;
        cout << "--------------------------------------" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";

        if (!getline(cin, line)) break; // EOF
        try {
            choice = stoi(line);
        } catch (...) {
            cout << "Invalid choice. Please enter 1, 2 or 3." << endl;
            continue;
        }

        clearScreen();

        switch (choice) {
        case 1:
            account.createAccount();
            break;
        case 2:
            account.loginBankAccount();
            break;
        case 3:
            cout << "Exiting..." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 3);
    return 0;
}
