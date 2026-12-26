#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <limits>
#include <sstream>
using namespace std;

// Bank Account Class
class BankAccount {
private:
    int accountNumber;
    string customerName;
    double balance;

public:
    BankAccount(int accNo, string name, double bal) {
        accountNumber = accNo;
        customerName = name;
        balance = bal;
    }

    int getAccountNumber() {
        return accountNumber;
    }

    string getCustomerName() {
        return customerName;
    }

    double getBalance() {
        return balance;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "\nDeposit successful!";
            cout << "\nUpdated Balance: Rs. "
                 << fixed << setprecision(2) << balance << endl;
        } else {
            cout << "\nInvalid deposit amount!\n";
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "\nInvalid withdrawal amount!\n";
        }
        else if (amount > balance) {
            cout << "\nInsufficient balance!\n";
        }
        else {
            balance -= amount;
            cout << "\nWithdrawal successful!";
            cout << "\nRemaining Balance: Rs. "
                 << fixed << setprecision(2) << balance << endl;
        }
    }

    void display() {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer Name  : " << customerName;
        cout << "\nBalance        : Rs. "
             << fixed << setprecision(2) << balance << endl;
    }
};

// Bank Management System Class
class BankManagementSystem {
private:
    vector<BankAccount> accounts;
    const string filename = "accounts.txt";

    void saveData() {
        ofstream file(filename);

        if (!file) {
            cout << "\nError saving account data!\n";
            return;
        }

        for (auto &acc : accounts) {
            file << acc.getAccountNumber() << "|"
                 << acc.getCustomerName() << "|"
                 << fixed << setprecision(2)
                 << acc.getBalance() << "\n";
        }

        file.close();
    }

    void loadData() {
        ifstream file(filename);

        if (!file) {
            return;
        }

        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string accNo, name, bal;

            if (getline(ss, accNo, '|') &&
                getline(ss, name, '|') &&
                getline(ss, bal)) {

                try {
                    int number = stoi(accNo);
                    double amount = stod(bal);

                    if (number > 0 && amount >= 0) {
                        accounts.emplace_back(number, name, amount);
                    }
                }
                catch (...) {
                    cout << "Skipping invalid account record.\n";
                }
            }
        }

        file.close();
    }

    int generateAccountNumber() {
        int maxNumber = 1000;

        for (auto &acc : accounts) {
            if (acc.getAccountNumber() > maxNumber) {
                maxNumber = acc.getAccountNumber();
            }
        }

        return maxNumber + 1;
    }

    int findAccount(int accNo) {
        for (int i = 0; i < (int)accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == accNo) {
                return i;
            }
        }

        return -1;
    }

    int readInteger(string message) {
        int value;

        while (true) {
            cout << message;

            if (cin >> value) {
                return value;
            }

            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    double readAmount(string message) {
        double amount;

        while (true) {
            cout << message;

            if (cin >> amount &&
                amount > 0 &&
                amount <= 1000000000) {
                return amount;
            }

            cout << "Enter a valid positive amount.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

public:
    BankManagementSystem() {
        loadData();
    }

    // Create New Account
    void createAccount() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string name;

        cout << "\nEnter Customer Name: ";
        getline(cin, name);

        if (name.empty() || name.find('|') != string::npos) {
            cout << "\nInvalid customer name!\n";
            return;
        }

        int accNo = generateAccountNumber();

        accounts.emplace_back(accNo, name, 0.0);

        saveData();

        cout << "\nAccount Created Successfully!";
        cout << "\nYour Account Number is: " << accNo << endl;
    }

    // Deposit Money
    void depositMoney() {
        int accNo = readInteger("\nEnter Account Number: ");

        int index = findAccount(accNo);

        if (index == -1) {
            cout << "\nAccount Not Found!\n";
            return;
        }

        double amount = readAmount("Enter Deposit Amount: Rs. ");

        accounts[index].deposit(amount);
        saveData();
    }

    // Withdraw Money
    void withdrawMoney() {
        int accNo = readInteger("\nEnter Account Number: ");

        int index = findAccount(accNo);

        if (index == -1) {
            cout << "\nAccount Not Found!\n";
            return;
        }

        double amount = readAmount("Enter Withdrawal Amount: Rs. ");

        accounts[index].withdraw(amount);
        saveData();
    }

    // Check Balance
    void checkBalance() {
        int accNo = readInteger("\nEnter Account Number: ");

        int index = findAccount(accNo);

        if (index == -1) {
            cout << "\nAccount Not Found!\n";
        } else {
            cout << "\n----- ACCOUNT DETAILS -----\n";
            accounts[index].display();
        }
    }

    // Display All Accounts
    void displayAllAccounts() {
        if (accounts.empty()) {
            cout << "\nNo Accounts Available!\n";
            return;
        }

        cout << "\n======= ALL BANK ACCOUNTS =======\n";

        for (auto &acc : accounts) {
            acc.display();
            cout << "--------------------------------\n";
        }
    }

    // Main Menu
    void run() {
        int choice;

        do {
            cout << "\n\n";
            cout << "====================================\n";
            cout << "       BANK MANAGEMENT SYSTEM       \n";
            cout << "====================================\n";
            cout << "1. Create New Account\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Check Account Balance\n";
            cout << "5. Display All Accounts\n";
            cout << "6. Exit\n";
            cout << "====================================\n";

            choice = readInteger("Enter Your Choice: ");

            switch (choice) {
                case 1:
                    createAccount();
                    break;

                case 2:
                    depositMoney();
                    break;

                case 3:
                    withdrawMoney();
                    break;

                case 4:
                    checkBalance();
                    break;

                case 5:
                    displayAllAccounts();
                    break;

                case 6:
                    cout << "\nThank you for using our Bank System!\n";
                    break;

                default:
                    cout << "\nInvalid Choice! Try Again.\n";
            }

        } while (choice != 6);
    }
};

// Main Function
int main() {
    BankManagementSystem bank;

    bank.run();

    return 0;
}