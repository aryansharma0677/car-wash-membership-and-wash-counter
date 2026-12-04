
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class CarWash {
public:
    static int totalWashes;

    static void countWash() {
        totalWashes++;
    }

    static void showTotal() {
        cout << "Total Washes: "
             << totalWashes << endl;
    }
};

int CarWash::totalWashes = 0;

class Plan {
public:
    const int washes;
    const float price;

    Plan(int w, float p) : washes(w), price(p) {}
};

class Member {
public:
    string name;
    int balance;
    Plan plan;

    Member(string n, Plan p)
        : name(n), balance(p.washes), plan(p) {}

    void washCar() {
        balance--;

        CarWash::countWash();

        ofstream file("washes.txt", ios::app);
        file << name << " - Car Washed\n";
        file.close();

        cout << "Car Washed Successfully!\n";
        cout << "Remaining Washes: "
             << balance << endl;
    }
};

int main() {
    Plan p1(5, 500);
    Member m("Aryan", p1);

    m.washCar();
    CarWash::showTotal();

    return 0;
}
