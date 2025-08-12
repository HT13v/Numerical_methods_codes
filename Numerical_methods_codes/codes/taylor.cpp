
#include <iostream>
#include <iomanip>
#include <cmath>

int main()
{
    double x0, y0, x_final, h;
    std::cout << "Enter initial x0      : "; std::cin >> x0;       // e.g. 1
    std::cout << "Enter initial y0      : "; std::cin >> y0;       // e.g. 0
    std::cout << "Enter final  x_final  : "; std::cin >> x_final;   // e.g. 1.2
    std::cout << "Enter step size  h    : "; std::cin >> h;        // e.g. 0.1

    if (h <= 0 || x_final <= x0) {
        std::cerr << "Step size must be positive and x_final > x0.\n";
        return 1;
    }

    int N = static_cast<int>(std::round((x_final - x0) / h));
    if (std::fabs(x0 + N * h - x_final) > 1e-12) {
        std::cerr << "Warning: (x_final - x0)/h is not an integer; "
                  << "rounding N to " << N << ".\n";
    }

    std::cout << "\nStep"
              << std::setw(12) << "x"
              << std::setw(18) << "y"
              << std::setw(12) << "y'"
              << std::setw(12) << "y''\n";
    std::cout << std::fixed << std::setprecision(8);

    double x = x0;
    double y = y0;

    for (int n = 0; n <= N; ++n) {
        // Derivatives at (x,y)
        double y1 = x + y;        // y'
        double y2 = 1.0 + y1;     // y''  (and also y''' and y^(4))

        // Print current data
        std::cout << n << std::setw(14) << x << std::setw(18) << y
                  << std::setw(12) << y1 << std::setw(12) << y2 << '\n';

        if (n == N) break;  // finished

        // Taylor update through h^4 term
        y +=  h               * y1
           + (h*h / 2.0)      * y2
           + (h*h*h / 6.0)    * y2   // y''' = y''
           + (h*h*h*h / 24.0) * y2;  // y^(4) = y''

        x += h;
    }

    std::cout << "\nApproximate solution at x = " << x << " is y ≈ " << y << '\n';
    return 0;
}
