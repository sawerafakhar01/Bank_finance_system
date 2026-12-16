#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct Account {
    int accountNumber;
    string holderName;
    string accountType;
    double balance;
};

const string FILE_NAME = "bank_accounts.txt";

void createAccount() {
    Account acc;
    ofstream outFile(FILE_NAME, ios::app);

    if (!outFile) {
        cout << "Error opening account records file!\n";
        return;
    }

    cout << "\n--- Open New Bank Account ---\n";
    cout << "Enter Account Number: ";
    cin >> acc.accountNumber;
    cin.ignore();

    cout << "Enter Account Holder Name: ";
    getline(cin, acc.holderName);

    cout << "Enter Account Type (Savings/Current): ";
    getline(cin, acc.accountType);

    cout << "Enter Initial Deposit (PKR): ";
    cin >> acc.balance;

    if (acc.balance < 0) {
        cout << "Initial deposit cannot be negative. Setting balance to 0.\n";
        acc.balance = 0;
    }

    outFile << acc.accountNumber << "|" << acc.holderName << "|"
            << acc.accountType << "|" << acc.balance << "\n";

    outFile.close();
    cout << "\n[Success] Bank account created successfully!\n";
}

void viewAllAccounts() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNo bank accounts found yet.\n";
        return;
    }

    cout << "\n=======================================================================\n";
    cout << left << setw(15) << "Account No"
         << setw(25) << "Account Holder"
         << setw(15) << "Type"
         << setw(15) << "Balance (PKR)" << "\n";
    cout << "=======================================================================\n";

    string line;
    bool hasRecords = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        hasRecords = true;

        size_t pos = 0;
        string tokens[4];
        int index = 0;

        while ((pos = line.find('|')) != string::npos && index < 3) {
            tokens[index++] = line.substr(0, pos);
            line.erase(0, pos + 1);
        }
        tokens[3] = line;

        cout << left << setw(15) << tokens[0]
             << setw(25) << tokens[1]
             << setw(15) << tokens[2]
             << setw(15) << fixed << setprecision(2) << stod(tokens[3]) << "\n";
    }

    if (!hasRecords) {
        cout << "No account records available.\n";
    }
    cout << "=======================================================================\n";
    inFile.close();
}

void updateBalance(bool isDeposit) {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNo bank accounts found.\n";
        return;
    }

    int targetAcc;
    double amount;
    cout << "\nEnter Account Number: ";
    cin >> targetAcc;

    cout << (isDeposit ? "Enter Deposit Amount (PKR): " : "Enter Withdrawal Amount (PKR): ");
    cin >> amount;

    if (amount <= 0) {
        cout << "\n[Error] Transaction amount must be greater than zero.\n";
        inFile.close();
        return;
    }

    ofstream tempFile("temp_accounts.txt");
    string line;
    bool found = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        size_t pos = 0;
        string tokens[4];
        int index = 0;

        while ((pos = line.find('|')) != string::npos && index < 3) {
            tokens[index++] = line.substr(0, pos);
            line.erase(0, pos + 1);
        }
        tokens[3] = line;

        int currentAcc = stoi(tokens[0]);
        double currentBal = stod(tokens[3]);

        if (currentAcc == targetAcc) {
            found = true;
            if (isDeposit) {
                currentBal += amount;
                cout << "\n[Success] PKR " << amount << " deposited. New Balance: PKR " << currentBal << "\n";
            } else {
                if (amount > currentBal) {
                    cout << "\n[Error] Insufficient funds! Current Balance: PKR " << currentBal << "\n";
                } else {
                    currentBal -= amount;
                    cout << "\n[Success] PKR " << amount << " withdrawn. Remaining Balance: PKR " << currentBal << "\n";
                }
            }
        }

        tempFile << tokens[0] << "|" << tokens[1] << "|" << tokens[2] << "|" << currentBal << "\n";
    }

    inFile.close();
    tempFile.close();

    remove(FILE_NAME.c_str());
    rename("temp_accounts.txt", FILE_NAME.c_str());

    if (!found) {
        cout << "\n[Info] Account number " << targetAcc << " not found.\n";
    }
}

void checkBalance() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNo bank accounts found.\n";
        return;
    }

    int searchAcc;
    cout << "\nEnter Account Number to check balance: ";
    cin >> searchAcc;

    string line;
    bool found = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        size_t pos = 0;
        string tokens[4];
        int index = 0;

        while ((pos = line.find('|')) != string::npos && index < 3) {
            tokens[index++] = line.substr(0, pos);
            line.erase(0, pos + 1);
        }
        tokens[3] = line;

        if (stoi(tokens[0]) == searchAcc) {
            found = true;
            cout << "\n--- Account Statement ---\n";
            cout << "Account Number : " << tokens[0] << "\n";
            cout << "Holder Name    : " << tokens[1] << "\n";
            cout << "Account Type   : " << tokens[2] << "\n";
            cout << "Current Balance: PKR " << fixed << setprecision(2) << stod(tokens[3]) << "\n";
            break;
        }
    }

    if (!found) {
        cout << "\n[Info] Account number " << searchAcc << " not found.\n";
    }
    inFile.close();
}

int main() {
    int choice;

    do {
        cout << "\n=========================================\n";
        cout << "   BANK FINANCE MANAGEMENT SYSTEM (C++)  \n";
        cout << "=========================================\n";
        cout << "1. Create New Account\n";
        cout << "2. Deposit Funds\n";
        cout << "3. Withdraw Funds\n";
        cout << "4. Balance Inquiry\n";
        cout << "5. View All Accounts\n";
        cout << "6. Exit\n";
        cout << "-----------------------------------------\n";
        cout << "Enter your choice (1-6): ";
        cin >> choice;

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                updateBalance(true);
                break;
            case 3:
                updateBalance(false);
                break;
            case 4:
                checkBalance();
                break;
            case 5:
                viewAllAccounts();
                break;
            case 6:
                cout << "\nThank you for using Bank Finance Management System. Goodbye!\n";
                break;
            default:
                cout << "\nInvalid choice! Please select 1-6.\n";
        }
    } while (choice != 6);

    return 0;
}
