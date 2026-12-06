#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdio>
using namespace std;

const char *FILE_NAME = "bank.dat";

struct Account {
    int accNo;
    char name[30];
    float balance;
};

// ---------- helper ----------
bool accountExists(int no) {
    ifstream in(FILE_NAME, ios::binary);
    Account a;
    while (in.read(reinterpret_cast<char *>(&a), sizeof(a)))
        if (a.accNo == no) return true;
    return false;
}

// ---------- features ----------
void createAccount() {
    Account a;
    cout << "Account number  : "; cin >> a.accNo;
    if (accountExists(a.accNo)) {
        cout << "Account already exists." << endl;
        return;
    }
    cout << "Name (one word) : "; cin >> a.name;
    cout << "Opening balance : "; cin >> a.balance;
    if (a.balance < 0) {
        cout << "Balance cannot be negative." << endl;
        return;
    }
    ofstream out(FILE_NAME, ios::binary | ios::app);
    if (!out) {
        cerr << "Error: cannot open file for writing." << endl;
        return;
    }
    out.write(reinterpret_cast<char *>(&a), sizeof(a));
    cout << "Account created successfully." << endl;
}

void updateBalance(bool deposit) {
    int no;
    float amt;
    cout << "Account number: "; cin >> no;
    cout << "Amount        : "; cin >> amt;
    if (amt <= 0) {
        cout << "Amount must be positive." << endl;
        return;
    }
    fstream f(FILE_NAME, ios::binary | ios::in | ios::out);
    if (!f) {
        cerr << "Error: no accounts found (cannot open file)." << endl;
        return;
    }
    Account a;
    while (f.read(reinterpret_cast<char *>(&a), sizeof(a))) {
        if (a.accNo == no) {
            if (!deposit && a.balance < amt) {
                cout << "Insufficient balance." << endl;
                return;
            }
            a.balance += deposit ? amt : -amt;
            f.seekp(-static_cast<int>(sizeof(a)), ios::cur);
            f.write(reinterpret_cast<char *>(&a), sizeof(a));
            cout << "Done. New balance = " << fixed << setprecision(2) << a.balance << endl;
            return;
        }
    }
    cout << "Account not found." << endl;
}

void searchAccount() {
    int no;
    cout << "Account number: "; cin >> no;
    ifstream in(FILE_NAME, ios::binary);
    if (!in) {
        cerr << "Error: no accounts found (cannot open file)." << endl;
        return;
    }
    Account a;
    while (in.read(reinterpret_cast<char *>(&a), sizeof(a))) {
        if (a.accNo == no) {
            cout << "Name: " << a.name << " | Balance: "
                 << fixed << setprecision(2) << a.balance << endl;
            return;
        }
    }
    cout << "Account not found." << endl;
}

void displayAll() {
    ifstream in(FILE_NAME, ios::binary);
    if (!in) {
        cerr << "Error: no accounts found (cannot open file)." << endl;
        return;
    }
    cout << left << setw(10) << "Acc No" << setw(15) << "Name" << "Balance" << endl;
    cout << string(35, '-') << endl;
    Account a;
    int count = 0;
    while (in.read(reinterpret_cast<char *>(&a), sizeof(a))) {
        cout << left << setw(10) << a.accNo << setw(15) << a.name
             << fixed << setprecision(2) << a.balance << endl;
        count++;
    }
    cout << "Total accounts: " << count << endl;
}

void deleteAccount() {
    int no;
    cout << "Account number to delete: "; cin >> no;
    ifstream in(FILE_NAME, ios::binary);
    if (!in) {
        cerr << "Error: no accounts found (cannot open file)." << endl;
        return;
    }
    ofstream out("temp.dat", ios::binary);
    if (!out) {
        cerr << "Error: cannot create temporary file." << endl;
        return;
    }
    Account a;
    bool found = false;
    while (in.read(reinterpret_cast<char *>(&a), sizeof(a))) {
        if (a.accNo == no) found = true;
        else out.write(reinterpret_cast<char *>(&a), sizeof(a));
    }
    in.close();
    out.close();
    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);
    cout << (found ? "Account deleted." : "Account not found.") << endl;
}

// ---------- main menu ----------
int main() {
    int choice;
    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Create account" << endl;
        cout << "2. Deposit" << endl;
        cout << "3. Withdraw" << endl;
        cout << "4. Search account" << endl;
        cout << "5. Display all accounts" << endl;
        cout << "6. Delete account" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: createAccount();   break;
            case 2: updateBalance(true);  break;
            case 3: updateBalance(false); break;
            case 4: searchAccount();   break;
            case 5: displayAll();      break;
            case 6: deleteAccount();   break;
            case 0: cout << "Thank you." << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    } while (choice != 0);
    return 0;
}