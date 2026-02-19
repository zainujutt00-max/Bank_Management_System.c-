#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib> // Include for system()
#include <cstring> // Include for C-string operations
#include <limits>  // Include for numeric_limits
using namespace std;
const int MAX_ACCOUNTS = 100; // Maximum number of accounts
// Structure for bank account
struct Account {
    int accountNumber;
    char name[50];
    char cnic[14]; // 13 digits + null terminator
    char phoneNumber[12]; // 11 digits + null terminator
    float balance;
};
// Function prototypes
void displayMenu(Account accounts[], int& numAccounts);
void addAccount(Account accounts[], int& numAccounts);
void deposit(Account accounts[], int numAccounts);
void withdraw(Account accounts[], int numAccounts);
void checkBalance(const Account accounts[], int numAccounts);
void transferMoney(Account accounts[], int numAccounts);
void closeAccount(Account accounts[], int& numAccounts);
void modifyAccount(Account accounts[], int numAccounts);
void viewAccounts(const Account accounts[], int numAccounts);
void save_data(const Account accounts[], int numAccounts);
void load_data(Account accounts[], int& numAccounts);
void cls(); // Clear screen function prototype
bool isValidName(const char* name); // Function to validate if a string contains only alphabetic characters
bool isValidCNIC(const char* cnic); // Function to validate CNIC
bool isValidPhoneNumber(const char* phoneNumber); // Function to validate phone number
// Function to clear the console screen
void cls() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
// Function to validate if a string contains only alphabetic characters
bool isValidName(const char* name) {
    for (int i = 0; name[i] != '\0'; ++i) {
        if (!isalpha(name[i]) && name[i] != ' ') {
            return false;
        }
    }
    return true;
}
// Function to validate CNIC
bool isValidCNIC(const char* cnic) {
    if (strlen(cnic) != 13) return false;
    for (int i = 0; i < 13; ++i) {
        if (!isdigit(cnic[i])) return false;
    }
    return true;
}
// Function to validate phone number
bool isValidPhoneNumber(const char* phoneNumber) {
    if (strlen(phoneNumber) != 11) return false;
    for (int i = 0; i < 11; ++i) {
        if (!isdigit(phoneNumber[i])) return false;
    }
    return true;
}
// Function to display menu
void displayMenu(Account accounts[], int& numAccounts) {
    int choice;
    do {
        system("cls"); // Clear the screen before displaying the menu
        cout << "\n\t\t\t\t\t===== Bank Management System =====\n";
        cout << "\t\t\t\t\t1. New Account\n";
        cout << "\t\t\t\t\t2. Deposit\n";
        cout << "\t\t\t\t\t3. Withdraw\n";
        cout << "\t\t\t\t\t4. Check Balance\n";
        cout << "\t\t\t\t\t5. Transfer Money\n";
        cout << "\t\t\t\t\t6. Close Account\n";
        cout << "\t\t\t\t\t7. Modify Account\n";
        cout << "\t\t\t\t\t8. View All Accounts\n";
        cout << "\t\t\t\t\t9. Exit\n";
        cout << "                 \n";
        cout << "\t\t\t\t\tEnter your choice: ";
        cin >> choice;
        cin.ignore(); // Clear newline character left by cin
        switch (choice) {
        case 1:
            addAccount(accounts, numAccounts);
            break;
        case 2:
            deposit(accounts, numAccounts);
            break;
        case 3:
            withdraw(accounts, numAccounts);
            break;
        case 4:
            checkBalance(accounts, numAccounts);
            break;
        case 5:
            transferMoney(accounts, numAccounts);
            break;
        case 6:
            closeAccount(accounts, numAccounts);
            break;
        case 7:
            modifyAccount(accounts, numAccounts);
            break;
        case 8:
            viewAccounts(accounts, numAccounts);
            break;
        case 9:
            cout << "\t\t\t\t\tExiting...\n";
            break;
        default:
            cout << "\t\t\t\t\tInvalid input! Please enter correct input.\n";
        }
        if (choice != 9) {
            cout << "\t\t\t\t\tPress Enter to continue...";
            cin.ignore();
            cin.get(); // Wait for user input
        }
    } while (choice != 9);
}
// Function to add account
void addAccount(Account accounts[], int& numAccounts) {
    if (numAccounts >= MAX_ACCOUNTS) {
        cout << "\t\t\t\t\tMaximum number of accounts reached!\n";
        return;
    }
    Account& acc = accounts[numAccounts];
    // Input validation loop
    while (true) {
        cout << "\t\t\t\t\tEnter Account Number: ";
        if (!(cin >> acc.accountNumber) || acc.accountNumber < 0) {
            cout << "\t\t\t\t\tInvalid account number. Please enter a valid positive integer.\n";
            cin.clear(); // Clear error state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
            continue;
        }
        // Check if account number already exists
        bool accountExists = false;
        for (int i = 0; i < numAccounts; ++i) {
            if (accounts[i].accountNumber == acc.accountNumber) {
                accountExists = true;
                break;
            }
        }
        if (accountExists) {
            cout << "\t\t\t\t\tAccount number already exists. Please enter a different account number.\n";
            continue;
        }
        cin.ignore(); // Clear newline character left by cin
        cout << "\t\t\t\t\tEnter Name: ";
        cin.getline(acc.name, 50);
        if (strlen(acc.name) == 0 || !isValidName(acc.name)) {
            cout << "\t\t\t\t\tInvalid name. Name cannot be empty and should only contain alphabetic characters.\n";
            continue;
        }
        cout << "\t\t\t\t\tEnter CNIC: ";
        cin.getline(acc.cnic, 14);
        if (!isValidCNIC(acc.cnic)) {
            cout << "\t\t\t\t\tInvalid CNIC. CNIC should be exactly 13 digits long.\n";
            continue;
        }
        cout << "\t\t\t\t\tEnter Phone Number: ";
        cin.getline(acc.phoneNumber, 12);
        if (!isValidPhoneNumber(acc.phoneNumber)) {
            cout << "\t\t\t\t\tInvalid phone number. Phone number should be exactly 11 digits long.\n";
            continue;
        }
        cout << "\t\t\t\t\tEnter Initial Balance: ";
        if (!(cin >> acc.balance) || acc.balance < 0) {
            cout << "\t\t\t\t\tInvalid initial balance. Please enter a valid positive number.\n";
            cin.clear(); // Clear error state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
            continue;
        }
        // Validation passed, break out of the loop
        break;
    }
    numAccounts++;
    cout << "\t\t\t\t\tCongratulations! Your account has been created successfully!\n";
    save_data(accounts, numAccounts); // Save data immediately after adding account
}
// Function to deposit money
void deposit(Account accounts[], int numAccounts) {
    int accNum;
    float amount;
    cout << "\t\t\t\t\tEnter Account Number: ";
    if (!(cin >> accNum)) {
        cout << "\t\t\t\t\tInvalid account number. Please enter a valid positive integer.\n";
        cin.clear(); // Clear error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        return;
    }
    cout << "\t\t\t\t\tEnter Amount to Deposit: ";
    if (!(cin >> amount) || amount < 0) {
        cout << "\t\t\t\t\tInvalid amount. Please enter a valid positive number.\n";
        cin.clear(); // Clear error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        return;
    }
    for (int i = 0; i < numAccounts; ++i) {
        if (accounts[i].accountNumber == accNum) {
            accounts[i].balance += amount;
            cout << "\t\t\t\t\tAmount deposited to your account successfully!\n";
            save_data(accounts, numAccounts); // Save data after deposit
            return;
        }
    }
    cout << "\t\t\t\t\tAccount not found!\n";
}
// Function to withdraw money
void withdraw(Account accounts[], int numAccounts) {
    int accNum;
    float amount;
    cout << "\t\t\t\t\tEnter Account Number: ";
    if (!(cin >> accNum)) {
        cout << "\t\t\t\t\tInvalid account number. Please enter a valid positive integer.\n";
        cin.clear(); // Clear error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        return;
    }

    cout << "\t\t\t\t\tEnter Amount to Withdraw: ";
    if (!(cin >> amount) || amount < 0) {
        cout << "\t\t\t\t\tInvalid amount. Please enter a valid positive number.\n";
        cin.clear(); // Clear error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        return;
    }
    for (int i = 0; i < numAccounts; ++i) {
        if (accounts[i].accountNumber == accNum) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                cout << "\t\t\t\t\tWithdrawal successful!\n";
                save_data(accounts, numAccounts); // Save data after withdrawal
            }
            else {
                cout << "\t\t\t\t\tInsufficient balance!\n";
            }
            return;
        }
    }
    cout << "\t\t\t\t\tAccount not found!\n";
}
// Function to check balance
void checkBalance(const Account accounts[], int numAccounts) {
    int accNum;
    cout << "\t\t\t\t\tEnter Account Number: ";
    if (!(cin >> accNum)) {
        cout << "\t\t\t\t\tInvalid account number. Please enter a valid positive integer.\n";
        cin.clear(); // Clear error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        return;
    }
    for (int i = 0; i < numAccounts; ++i) {
        if (accounts[i].accountNumber == accNum) {
            cout << "\t\t\t\t\tAccount Number: " << accounts[i].accountNumber << endl;
            cout << "\t\t\t\t\tName: " << accounts[i].name << endl;
            cout << "\t\t\t\t\tCNIC: " << accounts[i].cnic << endl;
            cout << "\t\t\t\t\tPhone Number: " << accounts[i].phoneNumber << endl;
            cout << "\t\t\t\t\tBalance: " << accounts[i].balance << endl;
            return;
        }
    }
    cout << "\t\t\t\t\tAccount not found!\n";
}
// Function to transfer money
void transferMoney(Account accounts[], int numAccounts) {
    int fromAccNum, toAccNum;
    float amount;
    cout << "\t\t\t\t\tEnter Source Account Number: ";
    if (!(cin >> fromAccNum)) {
        cout << "\t\t\t\t\tInvalid account number. Please enter a valid positive integer.\n";
        cin.clear(); // Clear error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        return;
    }
    cout << "\t\t\t\t\tEnter Destination Account Number: ";
    if (!(cin >> toAccNum)) {
        cout << "\t\t\t\t\tInvalid account number. Please enter a valid positive integer.\n";
        cin.clear(); // Clear error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        return;
    }
    cout << "\t\t\t\t\tEnter Amount to Transfer: ";
    if (!(cin >> amount) || amount < 0) {
        cout << "\t\t\t\t\tInvalid amount. Please enter a valid positive number.\n";
        cin.clear(); // Clear error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        return;
    }

    Account* fromAcc = nullptr, * toAcc = nullptr;
    for (int i = 0; i < numAccounts; ++i) {
        if (accounts[i].accountNumber == fromAccNum) {
            fromAcc = &accounts[i];
        }
        if (accounts[i].accountNumber == toAccNum) {
            toAcc = &accounts[i];
        }
    }
    if (fromAcc && toAcc) {
        if (fromAcc->balance >= amount) {
            fromAcc->balance -= amount;
            toAcc->balance += amount;
            cout << "\t\t\t\t\tTransfer successful!\n";
            save_data(accounts, numAccounts); // Save data after transfer
        }
        else {
            cout << "\t\t\t\t\tInsufficient balance in source account!\n";
        }
    }
    else {
        cout << "\t\t\t\t\tOne or both account numbers not found!\n";
    }
}
// Function to close an account
void closeAccount(Account accounts[], int& numAccounts) {
    int accNum;
    cout << "\t\t\t\t\tEnter Account Number to Close: ";
    if (!(cin >> accNum)) {
        cout << "\t\t\t\t\tInvalid account number. Please enter a valid positive integer.\n";
        cin.clear(); // Clear error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        return;
    }

    for (int i = 0; i < numAccounts; ++i) {
        if (accounts[i].accountNumber == accNum) {
            for (int j = i; j < numAccounts - 1; ++j) {
                accounts[j] = accounts[j + 1];
            }
            numAccounts--;
            cout << "\t\t\t\t\tAccount closed successfully!\n";
            save_data(accounts, numAccounts); // Save data after closing account
            return;
        }
    }
    cout << "\t\t\t\t\tAccount not found!\n";
}
// Function to modify an account
void modifyAccount(Account accounts[], int numAccounts) {
    int accNum;
    cout << "\t\t\t\t\tEnter Account Number to Modify: ";
    if (!(cin >> accNum)) {
        cout << "\t\t\t\t\tInvalid account number. Please enter a valid positive integer.\n";
        cin.clear(); // Clear error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
        return;
    }
    for (int i = 0; i < numAccounts; ++i) {
        if (accounts[i].accountNumber == accNum) {
            Account& acc = accounts[i];

            cout << "\t\t\t\t\tEnter New Name (current: " << acc.name << "): ";
            cin.ignore(); // Clear newline character left by cin
            cin.getline(acc.name, 50);
            if (strlen(acc.name) == 0 || !isValidName(acc.name)) {
                cout << "\t\t\t\t\tInvalid name. Name cannot be empty and should only contain alphabetic characters.\n";
                return;
            }
            cout << "\t\t\t\t\tEnter New CNIC (current: " << acc.cnic << "): ";
            cin.getline(acc.cnic, 14);
            if (!isValidCNIC(acc.cnic)) {
                cout << "\t\t\t\t\tInvalid CNIC. CNIC should be exactly 13 digits long.\n";
                return;
            }
            cout << "\t\t\t\t\tEnter New Phone Number (current: " << acc.phoneNumber << "): ";
            cin.getline(acc.phoneNumber, 12);
            if (!isValidPhoneNumber(acc.phoneNumber)) {
                cout << "\t\t\t\t\tInvalid phone number. Phone number should be exactly 11 digits long.\n";
                return;
            }

            cout << "\t\t\t\t\tAccount modified successfully!\n";
            save_data(accounts, numAccounts); // Save data after modifying account
            return;
        }
    }
    cout << "\t\t\t\t\tAccount not found!\n";
}
// Function to view all accounts
void viewAccounts(const Account accounts[], int numAccounts) {
    cout << "\t\t\t\t\t\t\t\t\t===== All Accounts =====\n";
    for (int i = 0; i < numAccounts; ++i) {
        cout << "\t\t\t\t\tAccount Number: " << accounts[i].accountNumber << endl;
        cout << "\t\t\t\t\tName: " << accounts[i].name << endl;
        cout << "\t\t\t\t\tCNIC: " << accounts[i].cnic << endl;
        cout << "\t\t\t\t\tPhone Number: " << accounts[i].phoneNumber << endl;
        cout << "\t\t\t\t\tBalance: " << accounts[i].balance << endl << endl;
    }
}
// Function to save data to file
void save_data(const Account accounts[], int numAccounts) {
    ofstream outFile("Bankrecord.txt", ios::trunc); // Open file in truncate mode to overwrite existing data
    if (outFile.is_open()) {
        for (int i = 0; i < numAccounts; ++i) {
            outFile << accounts[i].accountNumber << endl;
            outFile << accounts[i].name << endl;
            outFile << accounts[i].cnic << endl;
            outFile << accounts[i].phoneNumber << endl;
            outFile << accounts[i].balance << endl;
        }
        outFile.close();
        cout << "\t\t\t\t\tBank record written to file successfully!\n";
    }
    else {
        cout << "\t\t\t\t\tUnable to open the file to write bank data.\n";
    }
}
void load_data(Account accounts[], int& numAccounts) {
    ifstream inFile("Bankrecord.txt");
    if (inFile.is_open()) {
        numAccounts = 0;
        while (inFile >> accounts[numAccounts].accountNumber) {
            inFile.ignore(); // Ignore newline character after account number 
            inFile.getline(accounts[numAccounts].name, 50);
            inFile.getline(accounts[numAccounts].cnic, 14);
            inFile.getline(accounts[numAccounts].phoneNumber, 12);
            inFile >> accounts[numAccounts].balance;
            inFile.ignore(); // Ignore newline character after balance
            numAccounts++;
        }
        inFile.close();
        cout << "\t\t\t\t\tBank record loaded from file successfully!\n";
    }
    else {
        cout << "\t\t\t\t\tUnable to open the file to read bank data. Starting with an empty record.\n";
    }
}
int main() {
    system("cls");
    Account accounts[MAX_ACCOUNTS];
    int numAccounts = 0;
    load_data(accounts, numAccounts);
    displayMenu(accounts, numAccounts);
    return 0;
}

