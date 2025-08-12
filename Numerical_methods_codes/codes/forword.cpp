#include <iostream>
using namespace std;

#define MAX 10

// Function to create the forward difference table
void createForwardDiffTable(double y[MAX][MAX], int n) {
    for (int col = 1; col < n; col++) {
        for (int row = 0; row < n - col; row++) {
            y[row][col] = y[row + 1][col - 1] - y[row][col - 1];
        }
    }
}

// Function to calculate factorial manually
int factorial(int num) {
    int result = 1;
    for (int i = 2; i <= num; i++) {
        result *= i;
    }
    return result;
}

// Function to perform Newton Forward Interpolation
double newtonForward(double x[], double y[MAX][MAX], int n, double value) {
    double h = x[1] - x[0]; // assuming equal spacing
    double u = (value - x[0]) / h;

    double result = y[0][0]; // Start with y0
    double u_term = 1.0;

    for (int i = 1; i < n; i++) {
        u_term = u_term * (u - (i - 1)); // u(u-1)(u-2)...
        result = result + (u_term * y[0][i]) / factorial(i); // Add next term
    }

    return result;
}

int main() {
    int n;
    double x[MAX], y[MAX][MAX], value;

    cout << "Enter number of data points: ";
    cin >> n;

    cout << "Enter x and y values:\n";
    for (int i = 0; i < n; i++) {
        cin >> x[i] >> y[i][0]; // store y values in first column of y table
    }

    createForwardDiffTable(y, n); // build forward diff table

    cout << "\nForward Difference Table:\n";
    for (int i = 0; i < n; i++) {
        cout << x[i] << "\t";
        for (int j = 0; j < n - i; j++) {
            cout << y[i][j] << "\t";
        }
        cout << endl;
    }

    cout << "\nEnter value to interpolate: ";
    cin >> value;

    double result = newtonForward(x, y, n, value);
    cout << "\nInterpolated value at x = " << value << " is " << result << endl;

    return 0;
}
