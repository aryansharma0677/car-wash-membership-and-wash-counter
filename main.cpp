
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

class Plan {
public:
    const int washes;
    const float price;

    Plan(int w, float p) : washes(w), price(p) {}
};

class CarWash {
public:
    static int totalWashes;

    static void countWash() {
        totalWashes++;
    }

    static void showTotal() {
        cout << "\nTotal Washes Done: "
             << totalWashes << endl;
    }
};

int CarWash::totalWashes = 0;

class Member {
public:
    string name;
    int balance;
    Plan plan;

    Member(string n, Plan p)
        : name(n), balance(p.washes), plan(p) {}

    void washCar() {
        try {
            if (balance <= 0) {
                throw runtime_error("No washes remaining!");
            }

            balance--;
            CarWash::countWash();

            ofstream file("washes.txt", ios::app);

            if (!file) {
                throw runtime_error("File opening failed!");
            }

            file << name << " - Car Washed\n";
            file.close();

            cout << "\nCar Washed Successfully!";
            cout << "\nRemaining Washes: " << balance << endl;
        }
        catch (const exception& e) {
            cout << "\nError: " << e.what() << endl;
        }
    }

    void showStatement() {
        cout << "\n--- Membership Statement ---\n";
        cout << "Member Name: " << name << endl;
        cout << "Plan Washes: " << plan.washes << endl;
        cout << "Plan Price: Rs. " << plan.price << endl;
        cout << "Remaining Washes: " << balance << endl;
    }
};

int main() {
    Plan p1(5, 500);
    Member m("Aryan", p1);

    m.showStatement();

    m.washCar();
    m.washCar();

    m.showStatement();

    CarWash::showTotal();

    return 0;
}
