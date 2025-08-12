#include <iostream>
using namespace std;
double f(double x) {
    return x * x * x - x - 1;
}
double absolute(double x) {
    return (x < 0) ? -x : x;
}
double bisection(double a, double b, double tol, int max_iter) {
    if (f(a) * f(b) >= 0) {
        cout << "Invalid" << endl;
        return -1;
    }
    double c;
    for (int i = 0; i < max_iter; i++) {
        c = (a + b) / 2;
        cout << "Iteration " << i + 1 << ": x = " << c << " f(x) = " << f(c) << endl;
        if (absolute(f(c)) < tol) {
            return c;
        }
        if (f(c) * f(a) < 0) {
            b = c;
        } else {
            a = c;
        }
    }
    return c;
}
int main() {
    double a, b, tol = 0.0001;
    int max_iter;
    cout << "Enter interval [a, b]: ";
    cin >> a >> b;
    cout << "Maximum iterations: ";
    cin >> max_iter;
    double root = bisection(a, b, tol, max_iter);
    if (root != -1) {
        cout << "Approximate root: " << root << endl;
    }
    return 0;
}
