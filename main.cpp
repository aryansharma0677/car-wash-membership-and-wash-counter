
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

// Plan Class
class Plan {
private:
    const int washes;
    const float price;

    static int totalWashes;

public:
    Plan(int w, float p) : washes(w), price(p) {}

    int getWashes() const {
        return washes;
    }

    float getPrice() const {
        return price;
    }

    static void addWash() {
        totalWashes++;
    }

    static int getTotalWashes() {
        return totalWashes;
    }
};

int Plan::totalWashes = 0;


// Member Class
class Member {
private:
    string name;
    Plan plan;
    int balance;

public:
    Member(string n, const Plan& p)
        : name(n), plan(p), balance(p.getWashes()) {}

    string getName() const {
        return name;
    }

    int getBalance() const {
        return balance;
    }

    void showMember() const {
        cout << "\nMember Name: " << name << endl;
        cout << "Total Washes: " << plan.getWashes() << endl;
        cout << "Plan Price: Rs. " << plan.getPrice() << endl;
        cout << "Remaining Washes: " << balance << endl;
    }

    void useWash() {
        if (balance <= 0) {
            throw runtime_error("No washes remaining!");
        }

        balance--;
        Plan::addWash();
    }
};


// CarWash Class
class CarWash {
public:
    void washCar(Member& m) {
        ofstream file("washes.txt", ios::app);

        if (!file) {
            throw runtime_error("Unable to open file!");
        }

        m.useWash();

        file << "Member: " << m.getName()
             << " | Remaining Washes: "
             << m.getBalance() << endl;

        file.close();

        cout << "\nCar Wash Successful!" << endl;
        cout << "Remaining Washes: "
             << m.getBalance() << endl;
    }
};


// Menu Function
void startMenu(Member& member) {
    CarWash car;

    int choice;

    while (true) {
        cout << "\n===== CAR WASH SYSTEM =====\n";
        cout << "1. Show Membership Details\n";
        cout << "2. Wash Car\n";
        cout << "3. Total Completed Washes\n";
        cout << "4. Exit\n";

        cout << "\nEnter your choice: ";
        if (!(cin >> choice)) {
            cout << "Invalid input!" << endl;
            return;
        }

        try {
            switch (choice) {

            case 1:
                member.showMember();
                break;

            case 2:
                car.washCar(member);
                break;

            case 3:
                cout << "Total Completed Washes: "
                     << Plan::getTotalWashes() << endl;
                break;

            case 4:
                cout << "Thank you for using our service!";
                return;

            default:
                cout << "Invalid choice! Try again.\n";
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}


// Main Function
int main() {

    string name;
    int choice;

    cout << "===== CAR WASH MEMBERSHIP =====\n";

    cout << "Enter Member Name: ";
    getline(cin, name);

    cout << "\nSelect Your Membership Plan\n";
    cout << "1. 5 Washes - Rs. 500\n";
    cout << "2. 10 Washes - Rs. 900\n";
    cout << "3. 20 Washes - Rs. 1600\n";

    cout << "\nEnter Plan Choice: ";

    if (!(cin >> choice)) {
        cout << "Invalid input!";
        return 1;
    }

    if (choice == 1) {
        Plan p(5, 500);
        Member m(name, p);
        startMenu(m);
    }
    else if (choice == 2) {
        Plan p(10, 900);
        Member m(name, p);
        startMenu(m);
    }
    else if (choice == 3) {
        Plan p(20, 1600);
        Member m(name, p);
        startMenu(m);
    }
    else {
        cout << "Invalid Plan Selection!";
    }

    return 0;
}
