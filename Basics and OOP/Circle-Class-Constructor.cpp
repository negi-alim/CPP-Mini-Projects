#include <iostream>
using namespace std;

class Circle {
public:
    int diameter;
    int circumference;
    int area;

    // Initialize the circle properties using the given radius.
    Circle(int radius) {
        diameter = 2 * radius;
        circumference = 2 * radius * 3;
        area = radius * radius * 3;
    }
};

int main() {
    int radius;

    cout << "enter radius of your circle: ";
    cin >> radius;

    Circle circleObject(radius);

    cout << "the diameter of the circle: " << circleObject.diameter
         << "\n"
         << "the environment of the circle: "
         << circleObject.circumference
         << "\n"
         << " the area of the circle: "
         << circleObject.area;

    return 0;
}
