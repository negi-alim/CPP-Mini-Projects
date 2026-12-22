#include <stdlib.h>
#include <cstdlib>
#include <time.h>
#include <iostream>
using namespace std;

int main() {
    int targetNumber, currentNumber, sum = 0, invalidDigit;
    int i, j, k, l;

    cin >> targetNumber;

    int digits[targetNumber];

    i = 0;

    while (1) {

        // Reset all digit values before processing the current number.
        for (l = 0; l < targetNumber; l++) {
            digits[l] = 0;
        }

        // Extract the digits of the current number.
        for (currentNumber = i, j = 0, invalidDigit = 0;
             currentNumber > 0;
             j++, currentNumber = currentNumber / 10) {

            // Store the digit if it is either 1 or 2.
            if (currentNumber % 10 == 2 || currentNumber % 10 == 1) {
                digits[j] = currentNumber % 10;
            }
            else {
                // Mark the number as invalid if it contains another digit.
                invalidDigit = 1;
            }
        }

        // Calculate the sum of the stored digits.
        for (j = 0, sum = 0; j < targetNumber; j++) {
            sum = digits[j] + sum;
        }

        // Display the number if all its digits are valid and their sum
        // is equal to the target number.
        if (sum == targetNumber && invalidDigit == 0) {
            cout << targetNumber << "=";

            for (j = 0, k = 0; j < targetNumber; j++) {

                if (digits[j] == 1) {
                    k++;
                }

                if (digits[j] != 0) {
                    cout << digits[j] << "+";
                }
            }

            cout << '\b' << " " << '\b' << "\n";
        }

        if (k == targetNumber) {
            break;
        }

        i++;
    }
}
