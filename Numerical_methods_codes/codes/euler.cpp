#include <iostream>
#include <iomanip>
using namespace std;

double f(double x, double y) {
    return 1 - y;
}

int main() {
    double x0, y0, h, xn;
    int steps = 0;

    cout << "Enter initial value of x (x0): ";
    cin >> x0;
    cout << "Enter initial value of y (y0): ";
    cin >> y0;
    cout << "Enter step size (h): ";
    cin >> h;
    cout << "Enter the value of x at which y is required (xn): ";
    cin >> xn;
    double temp = x0;
    while (temp < xn) {
        steps++;
        temp += h;
    }

    cout << fixed << setprecision(3);
    cout << "\nStep-by-step computation:\n";
    cout << "Step\tX\t\Y\tf(x,y)\n";
    for (int i = 0; i < steps; i++) {
        double slope = f(x0, y0);
        cout << i + 1 << "\t" << x0 << "\t" << y0 << "\t" << slope << endl;
        y0 = y0 + h * slope;
        x0 = x0 + h;
    }

    cout << "\nThe approximate value of y at x = " << xn << " is: " << y0 << endl;
    return 0;
}
