
#include <iostream>
using namespace std;

class Plan {
public:
    const int washes;
    const float price;

    Plan(int w, float p) : washes(w), price(p) {
    }

    void showPlan() {
        cout << "Total Washes: " << washes << endl;
        cout << "Plan Price: Rs. " << price << endl;
    }
};

int main() {
    Plan p1(5, 500);

    cout << "Car Wash Membership Plan\n";
    p1.showPlan();

    return 0;
}
