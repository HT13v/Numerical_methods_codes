#include <iostream>
#define EPSILON 0.0001
using namespace std;
double f(double x) {
    return x * x - 3 * x + 2;
}
double df(double x) {
    return 2 * x - 3;
}
void newtonRaphson(double x0) {
    double x1;
    int iteration = 1;
    while (true) {
        double fx0 = f(x0);
        double dfx0 = df(x0);
        if (dfx0 == 0) {
            cout << "error!" << endl;
            return;
        }
        x1 = x0 - fx0 / dfx0;
        cout << "Iteration " << iteration << ": x = " << x1 << endl;
        if ((x1 - x0 < EPSILON) && (x1 - x0 > -EPSILON)) {
            cout << "Root: " << x1 << endl;
            return;
        }
        x0 = x1;
        iteration++;
    }
}
int main() {
    double guess;
    cout << "Enter initial guess: ";
    cin >> guess;
    newtonRaphson(guess);
    return 0;
}
