#include <iostream>
using namespace std;

double powerOfTen(int power) {
    double result = 1.0;
    if (power > 0) {
        for (int i = 0; i < power; i++) {
            result *= 10.0;
        }
    } else if (power < 0) {
        for (int i = 0; i < -power; i++) {
            result /= 10.0;
        }
    }
    return result;
}

double absoluteValue(double num) {
    return (num < 0) ? -num : num;
}

int floorLog10(double num) {
    if (num == 0) return 0;

    num = absoluteValue(num);
    int logValue = 0;

    while (num >= 10.0) {
        num /= 10.0;
        logValue++;
    }
    while (num < 1.0) {
        num *= 10.0;
        logValue--;
    }

    return logValue;
}

double roundNumber(double num) {
    int intPart = (int)num;
    double fraction = num - intPart;
    return (fraction >= 0.5) ? intPart + 1.0 : intPart;
}

void splitNumber(double num, double &intPart, double &fracPart) {
    intPart = (int)num;
    fracPart = num - intPart;
}

double bankersRounding(double num, int sigDigits) {
    if (num == 0) return 0;

    double sign = (num < 0) ? -1.0 : 1.0;
    num = absoluteValue(num);

    int log = floorLog10(num);
    double magnitude = powerOfTen(sigDigits - 1 - log);

    double scaledNum = num * magnitude;
    double intPart, fracPart;
    splitNumber(scaledNum, intPart, fracPart);

    if (fracPart == 0.5) {
        scaledNum = ((int)intPart % 2 == 0) ? intPart : intPart + 1.0;
    } else {
        scaledNum = roundNumber(scaledNum);
    }

    return sign * (scaledNum / magnitude);
}

int main() {
    double number;
    int sigDigits;
    cout << "Enter a number: ";
    cin >> number;
    cout << "Enter the number of significant digits: ";
    cin >> sigDigits;
    double roundedNumber = bankersRounding(number, sigDigits);
    cout << "Rounded result: " << roundedNumber << endl;
    return 0;
}
