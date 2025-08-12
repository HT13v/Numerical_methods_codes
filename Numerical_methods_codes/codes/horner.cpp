#include <iostream>
using namespace std;
void horner(int n, double a[], double x) {
    double p[100];
    p[n] = a[n];
    for (int i = n - 1; i >= 0; i--) {
        p[i] = (p[i + 1] * x) + a[i];
    }
    cout << "Computed P"<<n<<" to P0 values\n";
    for (int i = n; i >= 0; i--) {
        cout << "P" << i << " = " << p[i] << endl;
    }
}
int main() {
    int n;
    cout << "Enter the value of n: ";
    cin >> n;
    double a[100];
    cout << "Enter " << n + 1 << " vale from a0 to an: ";
    for (int i = 0; i <= n; i++) {
        cin >> a[i];
    }
    double x;
    cout << "Enter the value of x: ";
    cin >> x;
    horner(n, a, x);
    return 0;
}
