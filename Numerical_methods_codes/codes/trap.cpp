#include <iostream>
#include <iomanip>
using namespace std;

double f(double x) {
    return x / (1.0 + x);
}
int main() {
    double a, b, h, sum = 0.0;
    int n, i;
    cout << "Enter the lower limit (a): ";
    cin >> a;
    cout << "Enter the upper limit (b): ";
    cin >> b;
    cout << "Enter the number of intervals (n): ";
    cin >> n;
    h = (b - a) / n;
    double y0 = f(a);
    double yn = f(b);
    sum = y0 + yn;
    cout << fixed << setprecision(5);
    cout << "\nX\t\tf(x)\n";
    cout << a << "\t" << y0 << endl;
    for (i = 1; i < n; i++) {
        double x = a + i * h;
        double fx = f(x);
        sum += 2 * fx;
        cout << x << "\t" << fx << endl;
    }

    cout << b << "\t" << yn << endl;
    double result = (h / 2.0) * sum;

    cout << "\nApproximate integral using Trapezoidal Rule: " << setprecision(3) << result << " (correct to 3 significant figures)" << endl;

    return 0;
}
