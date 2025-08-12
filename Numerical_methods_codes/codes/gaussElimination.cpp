#include <iostream>
#include <iomanip>
using namespace std;

const int N = 3;

void printMatrix(float mat[N][N+1], const string& title) {
    cout << "\n" << title << ":\n";
    for (int i = 0; i < N; i++) {
        cout << "| ";
        for (int j = 0; j <= N; j++) {
            cout << setw(10) << fixed << setprecision(4) << mat[i][j] << " ";
        }
        cout << "|\n";
    }
    cout << endl;
}

void gaussElimination(float mat[N][N+1]) {
    cout << "\nInitial Augmented Matrix:";
    printMatrix(mat, "Initial Matrix");

    for (int i = 0; i < N; i++) {
        float diag = mat[i][i];
        if (diag == 0) {
            cout << "Mathematical Error: Division by zero!" << endl;
            return;
        }

        cout << "Normalizing row " << i+1 << ":\n";
        for (int j = 0; j <= N; j++) {
            mat[i][j] /= diag;
        }
        printMatrix(mat, "After Normalizing Row");

        for (int k = i + 1; k < N; k++) {
            float factor = mat[k][i];
            cout << "Eliminating row " << k+1 << " using row " << i+1 << " (factor = " << factor << "):\n";
            for (int j = 0; j <= N; j++) {
                mat[k][j] -= factor * mat[i][j];
            }
            printMatrix(mat, "After Elimination");
        }
    }

    cout << "Upper Triangular Matrix (after Forward Elimination):";
    printMatrix(mat, "Upper Triangular Matrix");

    float x[N];
    for (int i = N - 1; i >= 0; i--) {
        x[i] = mat[i][N];
        for (int j = i + 1; j < N; j++) {
            x[i] -= mat[i][j] * x[j];
        }
    }

    cout << "Back Substitution Result:\n";
    for (int i = 0; i < N; i++) {
        cout << "x" << i + 1 << " = " << fixed << setprecision(4) << x[i] << endl;
    }
}

int main() {
    float mat[N][N+1];

    cout << "Enter coefficients of 3 equations (3 variables):" << endl;
    for (int i = 0; i < N; i++) {
        cout << "Equation " << i + 1 << " (a" << i+1 << "1 a" << i+1 << "2 a" << i+1 << "3 b" << i+1 << "): ";
        for (int j = 0; j <= N; j++) {
            cin >> mat[i][j];
        }
    }

    gaussElimination(mat);

    return 0;
}
