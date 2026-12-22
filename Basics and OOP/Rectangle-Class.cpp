#include <iostream>
using namespace std;

class Rectangle {
public:
    int length;
    int width;
    int circumference;
    int area;

    // Initialize the rectangle properties using its dimensions.
    Rectangle(int rectangleLength, int rectangleWidth) {
        length = rectangleLength;
        width = rectangleWidth;
        circumference = 2 * rectangleLength + 2 * rectangleWidth;
        area = rectangleLength * rectangleWidth;
    }
};

int main() {
    int length, width;

    cout << "enter length of your rectangle: ";
    cin >> length;

    cout << "enter width of your rectangle: ";
    cin >> width;

    Rectangle rectangleObject(length, width);

    cout << "the environment of the rectangle: "
         << rectangleObject.circumference
         << "\n"
         << " the area of the rectangle: "
         << rectangleObject.area;

    return 0;
}
