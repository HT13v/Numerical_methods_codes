#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

#define _26 10

int main() {
    int n, i, j, k = 0;
    double A[_26][_26], B[_26], x[_26], x_new[_26];
    double tolerance;

    cout << "Enter the number of equations (NOTE: MAX is 10): ";
    cin >> n;

    cout << "\nEnter the coefficients of the equations (row-wise):\n";
    for (i = 0; i < n; i++) {
        cout << "Equation " << i + 1 << ":\n";
        for (j = 0; j < n; j++) {
            cout << "A[" << i + 1 << "][" << j + 1 << "]: ";
            cin >> A[i][j];
        }
    }

    cout << "\nEnter the constants (right-hand side):\n";
    for (i = 0; i < n; i++) {
        cout << "B[" << i + 1 << "]: ";
        cin >> B[i];
    }

    // Initial guess set to 0
    for (i = 0; i < n; i++) {
        x[i] = 0.0;
    }

    cout << "\nEnter tolerance value (e.g., 0.0001): ";
    cin >> tolerance;

    cout << fixed << setprecision(6);
    cout << "\n===== Jacobi Iteration Steps =====\n\n";

    bool converged = false;
    while (!converged) {
        k++;
        converged = true;

        cout << "Iteration " << k << ":\n";
        for (i = 0; i < n; i++) {
            double sum = B[i];
            cout << "x" << i + 1 << " = ( " << B[i];

            for (j = 0; j < n; j++) {
                if (j != i) {
                    sum -= A[i][j] * x[j];
                    cout << " - " << A[i][j] << "*x" << j + 1 << "(" << x[j] << ")";
                }
            }

            x_new[i] = sum / A[i][i];
            cout << " ) / " << A[i][i] << " = " << x_new[i] << endl;

            // Check if the new value is within tolerance
            if (fabs(x_new[i] - x[i]) > tolerance) {
                converged = false;
            }
        }

        // Update values for next iteration
        for (i = 0; i < n; i++) {
            x[i] = x_new[i];
        }

        cout << "\nVariables after iteration " << k << ": ";
        for (i = 0; i < n; i++) {
            cout << "x" << i + 1 << " = " << x[i] << "  ";
        }
        cout << "\n-----------------------------------\n";

        // Safety limit to prevent infinite loops
        if (k > 1000) {
            cout << "❌ The method did not converge within 1000 iterations.\n";
            break;
        }
    }

    cout << "\n Approximate solution after " << k << " iterations:\n";
    for (i = 0; i < n; i++) {
        cout << "x" << i + 1 << " = " << x[i] << endl;
    }

    return 0;
}
