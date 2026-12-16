#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

double f(double x)
{
    return 0.25 * x * x * x + x - 1.2502;
}

double phi(double x)
{
    return x - 0.4 * f(x);
}

int main()
{
    double x0 = 0.0;
    double x1;
    double eps = 0.000001;
    int step = 0;

    do
    {
        x1 = phi(x0);
        step++;
        if (fabs(x1 - x0) < eps)
        {
            break;
        }
        x0 = x1;
    }
    while (true);

    cout << fixed << setprecision(4);
    cout << "Корень x = " << x1 << endl;
    cout << "Количество итераций: " << step << endl;

    return 0;
}
