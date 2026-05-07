#include <iostream>
#include <vector>
using namespace std;

// ---------------- BASE CLASS ----------------
class User {
protected:
    string name;
    int id;

public:
    User(string n, int i) : name(n), id(i) {}
};

// ---------------- STUDENT ----------------
class Student : public User {
private:
    int Balance;

public:
    Student(string n, int i) : User(n, i), Balance(0) {}

    int getId() {
        return id;
    }

    void show() {
        cout << "ID: " << id << " | Balance: " << Balance << endl;
    }

    bool canDebit(int amount) {
        if (Balance < amount) {
            cout << "Insufficient Balance\n";
            return false;
        }
        return true;
    }

    void credit(int amount) {
        Balance += amount;
    }

    void debit(int amount) {
        if (canDebit(amount)) {
            Balance -= amount;
        }
    }
};

// ---------------- ADMIN ----------------
class Admin {
private:
    int accessCode;

public:
    Admin(int code) : accessCode(code) {}

    bool authenticate() {
        int input;
        cout << "Enter Admin Access Code: ";
        cin >> input;

        if (input == accessCode) return true;

        cout << "Invalid Access Code\n";
        return false;
    }
};

// ---------------- POLYMORPHISM BASE ----------------
class Transaction {
public:
    virtual void execute(vector<Student> &students, int index) = 0;
    virtual ~Transaction() {}
};

// ---------------- CREDIT ----------------
class CreditTransaction : public Transaction {
private:
    int type;

public:
    CreditTransaction(int t) : type(t) {}

    void execute(vector<Student> &students, int index) override {
        int amount = 0;

        if(type == 1) amount = 100;
        else if(type == 2) amount = 50;
        else if(type == 3) amount = 25;
        else if(type == 4) amount = 5;
        else {
            cout << "Invalid Credit Type\n";
            return;
        }

        students[index].credit(amount);
        cout << "Credited: " << amount << endl;
    }
};

// ---------------- DEBIT ----------------
class DebitTransaction : public Transaction {
private:
    int type;

public:
    DebitTransaction(int t) : type(t) {}

    void execute(vector<Student> &students, int index) override {
        int amount = 0;

        if(type == 2) amount = 20;
        else if(type == 3) amount = 5;
        else {
            cout << "Invalid Debit Type\n";
            return;
        }

        students[index].debit(amount);
        cout << "Debited: " << amount << endl;
    }
};

// ---------------- TRADE ----------------
class TradeTransaction : public Transaction {
public:
    void execute(vector<Student> &students, int index) override {

        int targetId;
        cout << "Enter Trader ID: ";
        cin >> targetId;

        for(int i = 0; i < students.size(); i++){
            if(students[i].getId() == targetId){

                int amount;
                cout << "Enter Amount: ";
                cin >> amount;

                if(students[index].canDebit(amount)){
                    students[index].debit(amount);
                    students[i].credit(amount);
                    cout << "Trade Successful\n";
                }
                return;
            }
        }

        cout << "Invalid ID\n";
    }
};

// ---------------- MAIN ----------------
int main() {

    vector<Student> students;

    students.push_back(Student("Badusha", 101));
    students.push_back(Student("Rahul", 102));

    while(true) {

        cout << "\n===== MENU =====\n";
        cout << "1. Credit (Admin Only)\n";
        cout << "2. Debit\n";
        cout << "3. Trade\n";
        cout << "4. Show Balance\n";
        cout << "5. Exit\n";

        int choice;
        cin >> choice;

        if(choice == 5) break;

        if(choice == 4){
            for(auto &s : students){
                s.show();
            }
            continue;
        }

        int index;
        cout << "Enter Student Number (1/2): ";
        cin >> index;
        index--;

        if(index < 0 || index >= students.size()){
            cout << "Invalid student\n";
            continue;
        }

        Transaction *t = nullptr;

        // ---------------- CREDIT ----------------
        if(choice == 1){
            Admin admin(2525);

            if(!admin.authenticate()) continue;

            int type;
            cout << "1. College Contribution (+100)\n";
            cout << "2. Innovation & Projects (+50)\n";
            cout << "3. Academic Contribution (+25)\n";
            cout << "4. Extra Skill (+5)\n";
            cin >> type;

            t = new CreditTransaction(type);
        }

        // ---------------- DEBIT ----------------
        else if(choice == 2){
            int type;
            cout << "1. Marketplace (Use Trade Option)\n";
            cout << "2. College Privileges (-20) [ADMIN]\n";
            cout << "3. Fine (-5) [ADMIN]\n";
            cin >> type;

            if(type == 2 || type == 3){
                Admin admin(2525);
                if(!admin.authenticate()) continue;
            }

            if(type == 1){
                cout << "Use Trade option instead.\n";
                continue;
            }

            t = new DebitTransaction(type);
        }

        // ---------------- TRADE ----------------
        else if(choice == 3){
            t = new TradeTransaction();
        }

        else{
            cout << "Invalid option\n";
            continue;
        }

        if(t != nullptr){
            t->execute(students, index);   // 🔥 POLYMORPHISM
            delete t;
        }
    }

    return 0;
}