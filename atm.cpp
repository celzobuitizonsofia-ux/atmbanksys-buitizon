#include <iostream>
#include <fstream> 
using namespace std;

class Bank {
private:
    int accountPin, accountId;
    string accountName;
    double accountBalance;

public:

    void setPin(int pin){ 
	accountPin = pin;
	}
	
    void setId(int id){
	accountId = id;
	}
	
    void setName(string name){ 
	accountName = name;
	}
	
	
    void setBalance(double balance) { 
	accountBalance = balance; 
	}


    int getPin(){ 
	return accountPin; 
	}
	
    int getId() { 
	return accountId; 
	}
	
	
    string getName(){ 
	return accountName; 
	}
	
    double getBalance(){ 
	return accountBalance; 
	}


    void displayAccount() {
        cout << "\n----- ACCOUNT INFO -----\n";
        cout << "ID: " << accountId << endl;
        cout << "Name: " << accountName << endl;
        cout << "Balance: " << accountBalance << endl;
    }

    void deposit(double amount) {
        accountBalance += amount;
        cout << "Deposit successful!\n";
    }

    void withdraw(double amount) {
        if (amount > accountBalance) {
            cout << "Insufficient balance!\n";
        } else {
            accountBalance -= amount;
            cout << "Withdrawal successful!\n";
        }
    }

    void changePin(int newPin) {
        accountPin = newPin;
        cout << "PIN changed successfully!\n";
    }

    void saveToFile() {
        ifstream inputFile("Info.txt");
        ofstream tempFile("temp.txt");

        int fileId, filePin;
        string fileName;
        double fileBalance;

        while (inputFile >> fileId >> fileName >> filePin >> fileBalance) {
            if (fileId == accountId) {
                tempFile << accountId << " " << accountName << " "
                         << accountPin << " " << accountBalance << endl;
            } else {
                tempFile << fileId << " " << fileName << " "
                         << filePin << " " << fileBalance << endl;
            }
        }

        inputFile.close();
        tempFile.close();

        remove("Info.txt");
        rename("temp.txt", "Info.txt");
    }
};

int main() {
    Bank account;
    string inputName;
    int inputPin;

    ifstream inputFile("Info.txt");

    cout << "Enter Account Name: ";
    cin >> inputName;
    cout << "Enter PIN: ";
    cin >> inputPin;

    bool isFound = false;

    int fileId, filePin;
    string fileName;
    double fileBalance;

    while (inputFile >> fileId >> fileName >> filePin >> fileBalance) {
        if (fileName == inputName && filePin == inputPin) {
            account.setId(fileId);
            account.setName(fileName);
            account.setPin(filePin);
            account.setBalance(fileBalance);
            isFound = true;
            break;
        }
    }

    inputFile.close();

    if (!isFound) {
        cout << "Invalid login!\n";
        return 0;
    }

    int userChoice;
    double transactionAmount;
    int newPin;

    do {
        cout << "\n----- ATM MENU -----\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Change PIN\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> userChoice;

        switch (userChoice) { 
        case 1:
            account.displayAccount();
            break;

        case 2:
            cout << "Enter amount to deposit: ";
            cin >> transactionAmount;
            account.deposit(transactionAmount);
            account.saveToFile();
            break;

        case 3:
            cout << "Enter amount to withdraw: ";
            cin >> transactionAmount;
            account.withdraw(transactionAmount);
            account.saveToFile();
            break;

        case 4:
            cout << "Enter new PIN: ";
            cin >> newPin;
            account.changePin(newPin);
            account.saveToFile();
            break;

        case 5:
            cout << "Thank you for using Automated Teller Machine(ATM)!\n"; 
			break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (userChoice != 5);

    return 0;
}