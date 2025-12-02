#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <functional>
#include <iomanip>
#include <stdexcept>
#include <algorithm>

using namespace std;

//Transaction Class
struct Transaction {
    string date;
    string category;
    string item;
    double amount;
    Transaction* next;

    //Constructor to initialize a transaction
    Transaction(string d, string c, string i, double a)
        : date(d), category(c), item(i), amount(a), next(nullptr) {}

    //Convert transaction to CSV format
    string toCSV() const {
        return date + "," + category + "," + item + "," + to_string(amount);
    }

    //Display transaction
    void displayTransaction() const {
        cout << "Date: " << date << ", Category: " << category 
             << ", Item: " << item << ", Amount: " << amount << endl;
    }
};

//linked list for transactions
Transaction* transactionList = nullptr;

string hashPassword(const string& password) {
    hash<string> hashFn;
    size_t hashedValue = hashFn(password);

    stringstream ss;
    ss << hex << setw(16) << setfill('0') << hashedValue;  // Convert to hex format
    return ss.str();
}

//Register User
void registerUser(const string& username, const string& password) {
    string hashedPassword = hashPassword(password);
    ofstream file("users.txt", ios::app); //append  user.txt file
    file << username << "," << hashedPassword << endl;
    file.close();
    cout << "User registered successfully!" << endl;
}

//function to convert a string to lowercase
string toLowerCase(const string& str) {
    string lowerStr = str;
    transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
    return lowerStr;
}

//Authenticate User
bool authenticateUser(const string& username, const string& password) {
    string hashedPassword = hashPassword(password);
    ifstream file("users.txt");
    string line, fileUsername, filePassword;

    while (getline(file, line)) {
        stringstream ss(line);
        getline(ss, fileUsername, ',');
        getline(ss, filePassword, ',');

        if (toLowerCase(fileUsername) == toLowerCase(username) && filePassword == hashedPassword) {
            return true;
        }
    }
    return false;
}

//Function to validate date format (DD/MM/YYYY)
bool isValidDate(const string& date) {
    if (date.length() != 10) return false;
    if (date[2] != '/' || date[5] != '/') return false;
    return true;
}

//Function to validate amount
bool isValidAmount(double amount) {
    return amount > 0;
}

//Function to add a new transaction and save to a file
void addTransaction(string date, string category, string item, double amount) {
    try {
        if (!isValidDate(date)) {
            throw invalid_argument("Invalid date format. Use DD/MM/YYYY.");
        }
        if (!isValidAmount(amount)) {
            throw invalid_argument("Amount must be greater than zero.");
        }

        //Create a new transaction object and add it to the linked list
        Transaction* newTransaction = new Transaction(date, category, item, amount);
        newTransaction->next = transactionList;
        transactionList = newTransaction;
        cout << "Transaction added successfully!" << endl;

        
        ofstream file("transactions.csv", ios::app);
        if (file.is_open()) {
            //Write the transaction to the file in CSV format
            file << newTransaction->toCSV() << endl;
            file.close();
        } else {
            throw runtime_error("Could not open transactions file for writing.");
        }
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    } catch (const exception& e) {
        cout << "Unexpected error: " << e.what() << endl;
    }
}


//Function to display all transactions
void displayTransactions() {
    if (!transactionList) {
        cout << "No transactions available." << endl;
        return;
    }
    Transaction* temp = transactionList;
    while (temp) {
        temp->displayTransaction();
        temp = temp->next;
    }
}

//Function to load transactions from file with error handling
void loadTransactions() {
    try {
        ifstream file("transactions.csv");
        
        //Check if the file exists and can be opened
        if (!file.is_open()) {
            cout << "No previous transactions found, starting fresh." << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string date, category, item;
            double amount;
            getline(ss, date, ',');
            getline(ss, category, ',');
            getline(ss, item, ',');
            ss >> amount;

            addTransaction(date, category, item, amount);  //Add transaction to list
        }
        file.close();
    } catch (const runtime_error& e) {
        cout << "Error loading transactions: " << e.what() << endl;
    }
}

//Main Menu
void showMenu() {
    int choice;
    while (true) {
        cout << "\n--- Personal Finance Tracker ---" << endl;
        cout << "1. Register New User" << endl;
        cout << "2. Login" << endl;
        cout << "3. Add Transaction" << endl;
        cout << "4. Display All Transactions" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            string username, password;
            cout << "Enter a new username: ";
            cin >> username;
            cout << "Enter a new password: ";
            cin >> password;
            registerUser(username, password);
        } else if (choice == 2) {
            string username, password;
            cout << "Enter username: ";
            cin >> username;
            cout << "Enter password: ";
            cin >> password;
            if (authenticateUser(username, password)) {
                cout << "Login successful!" << endl;
            } else {
                cout << "Invalid username or password!" << endl;
            }
        } else if (choice == 3) {
            string date, category, item;
            double amount;
            cout << "Enter the transaction date (DD/MM/YYYY): ";
            cin >> date;
            cout << "Enter category (Gold/Silver/Diamond): ";
            cin >> category;
            cout << "Enter item (Ring/Necklace): ";
            cin >> item;
            cout << "Enter amount: ";
            cin >> amount;
            addTransaction(date, category, item, amount);
        } else if (choice == 4) {
            displayTransactions();
        } else if (choice == 5) {
            cout << "Exiting program..." << endl;
            break;
        } else {
            cout << "Invalid choice, please try again." << endl;
        }
    }
}

int main() {
    loadTransactions();
    showMenu();
    return 0;
}
