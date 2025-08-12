#include <iostream>
#include <iomanip>
using namespace std;

const int N = 3;

void printMatrix(float mat[N][N], const string& name) {
    cout << name << " = " << endl;
    for (int i = 0; i < N; i++) {
        cout << "| ";
        for (int j = 0; j < N; j++) {
            cout << setw(6) << mat[i][j] << " ";
        }
        cout << "|\n";
    }
    cout << endl;
}

void printVector(float vec[N], const string& name) {
    cout << name << " = [ ";
    for (int i = 0; i < N; i++) {
        cout << vec[i] << " ";
    }
    cout << "]" << endl << endl;
}
float determinant(float a[N][N]) {
    float det = a[0][0] * (a[1][1]*a[2][2] - a[1][2]*a[2][1])
              - a[0][1] * (a[1][0]*a[2][2] - a[1][2]*a[2][0])
              + a[0][2] * (a[1][0]*a[2][1] - a[1][1]*a[2][0]);
    return det;
}

void cofactor(float a[N][N], float cof[N][N]) {
    cof[0][0] =  (a[1][1]*a[2][2] - a[1][2]*a[2][1]);
    cof[0][1] = -(a[1][0]*a[2][2] - a[1][2]*a[2][0]);
    cof[0][2] =  (a[1][0]*a[2][1] - a[1][1]*a[2][0]);

    cof[1][0] = -(a[0][1]*a[2][2] - a[0][2]*a[2][1]);
    cof[1][1] =  (a[0][0]*a[2][2] - a[0][2]*a[2][0]);
    cof[1][2] = -(a[0][0]*a[2][1] - a[0][1]*a[2][0]);

    cof[2][0] =  (a[0][1]*a[1][2] - a[0][2]*a[1][1]);
    cof[2][1] = -(a[0][0]*a[1][2] - a[0][2]*a[1][0]);
    cof[2][2] =  (a[0][0]*a[1][1] - a[0][1]*a[1][0]);
}

void transpose(float mat[N][N], float trans[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            trans[j][i] = mat[i][j];
}

void multiply(float inv[N][N], float B[N], float X[N]) {
    for (int i = 0; i < N; i++) {
        X[i] = 0;
        for (int j = 0; j < N; j++) {
            X[i] += inv[i][j] * B[j];
        }
    }
}

int main() {
    float A[N][N], B[N];

    cout << "Enter the 3x3 matrix A (row by row):" << endl;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> A[i][j];

    cout << "Enter the constant vector B (3 values):" << endl;
    for (int i = 0; i < N; i++)
        cin >> B[i];

    printMatrix(A, "Matrix A");
    printVector(B, "Vector B");

    float detA = determinant(A);
    cout << "Determinant of A = " << detA << endl << endl;

    if (detA == 0) {
        cout << "Matrix A is singular, inverse does not exist." << endl;
        return 0;
    }

    float cof[N][N], adj[N][N], inv[N][N];

    cofactor(A, cof);
    printMatrix(cof, "Cofactor Matrix");

    transpose(cof, adj);
    printMatrix(adj, "Adjugate Matrix (Transpose of Cofactor)");

    // A^-1 = adj(A) / det(A)
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            inv[i][j] = adj[i][j] / detA;

    printMatrix(inv, "Inverse of A (A^-1)");

    float X[N];
    multiply(inv, B, X);

    cout << "Solution (X = A^-1 * B):\n";
    for (int i = 0; i < N; i++)
        cout << "x" << i + 1 << " = " << X[i] << endl;

    return 0;
}
