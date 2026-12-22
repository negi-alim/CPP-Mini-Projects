
#include <iostream>
using namespace std;

class Circle {
public:

    // Calculate the diameter of the circle.
    int diameter(int radius) {
        int diameterValue = 2 * radius;
        return diameterValue;
    }

    // Calculate the circumference of the circle.
    int circumference(int radius) {
        int circumferenceValue = 2 * radius * 3;
        return circumferenceValue;
    }

    // Calculate the area of the circle.
    int area(int radius) {
        int areaValue = radius * radius * 3;
        return areaValue;
    }
};

int main() {
    int radius;

    cout << "enter radius of your circle: ";
    cin >> radius;

    Circle circleObject;

    cout << "the diameter of the circle: "
         << circleObject.diameter(radius)
         << "\n"
         << "the environment of the circle: "
         << circleObject.circumference(radius)
         << "\n"
         << " the area of the circle: "
         << circleObject.area(radius);

    return 0;
}