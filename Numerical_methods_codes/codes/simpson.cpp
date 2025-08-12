#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>

double f(double x) { return std::sin(x); }
// ---------------------------------------------------------------------------

int main() {
    std::cout << "=== Simpson’s 1/3 Rule ===\n"
              << "(0) Function mode  (program computes y_i = f(x_i))\n"
              << "(1) Data mode      (you enter every y_i yourself)\n"
              << "Choose mode (0/1): ";

    int mode;
    std::cin >> mode;
    if (mode != 0 && mode != 1) {
        std::cerr << "Invalid mode.\n";
        return 1;
    }

    double a, b;
    int n;

    std::cout << "Lower limit a  : "; std::cin >> a;
    std::cout << "Upper limit b  : "; std::cin >> b;
    std::cout << "Sub‑intervals n (even): "; std::cin >> n;

    if (n <= 0 || n % 2 != 0) {
        std::cerr << "Error: n must be a positive *even* integer.\n";
        return 1;
    }
    if (b <= a) {
        std::cerr << "Error: upper limit must be greater than lower limit.\n";
        return 1;
    }

    double h = (b - a) / n;
    std::vector<double> y(n + 1);

    if (mode == 0) {
        // -------- Function mode ------------------------------------------------
        for (int i = 0; i <= n; ++i) {
            double xi = a + i * h;
            y[i] = f(xi);
        }
    } else {
        // -------- Data mode ----------------------------------------------------
        std::cout << "\nEnter the y‑values y0..y" << n << " separated by spaces:\n";
        for (int i = 0; i <= n; ++i) {
            std::cout << "y" << i << ": ";
            std::cin >> y[i];
        }
    }

    // -------------- Simpson’s 1/3 summation -----------------------------------
    double sumOdd  = 0.0;   // y1 + y3 + ... + y_{n‑1}
    double sumEven = 0.0;   // y2 + y4 + ... + y_{n‑2}

    for (int i = 1; i < n; ++i) {
        if (i % 2 == 0)
            sumEven += y[i];
        else
            sumOdd  += y[i];
    }

    double integral = (h / 3.0) * (y[0] + 4.0 * sumOdd + 2.0 * sumEven + y[n]);

    // ----------------- Output --------------------------------------------------
    std::cout << std::fixed << std::setprecision(10)
              << "\nh = " << h
              << "\nIntegral ≈ " << integral << '\n';

    return 0;
}
