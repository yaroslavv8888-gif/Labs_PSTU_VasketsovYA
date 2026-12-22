#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

using namespace std;

// Вычисляет значение функции, корень которой ищем.
double F(double x) {
    return 0.25 * x * x * x + x - 1.2502;
}

// Приведение 0.25*x^3 + x - 1.2502 = 0 к виду x = phi(x) без параметра lambda:
// x * (0.25 * x^2 + 1) = 1.2502  =>  x = 1.2502 / (0.25 * x^2 + 1).
// Вычисляет следующее приближение по текущему x.
double phi(double x) {
    return 1.2502 / (0.25 * x * x + 1.0);
}

// На [0, 2] выполнено max |phi'(x)| <= 0.4061 < 0.41 < 1.
// Повторяет x = g(x), пока оценка ошибки превышает eps.
double iterate(double (*g)(double), double x, double eps) {
    constexpr double q = 0.41;
    if (!g || !(x >= 0 && x <= 2) || !(eps > 0) || !isfinite(eps))
        throw invalid_argument("Проверьте функцию, x0 и точность.");

    cout << " n       x(n-1)           phi(x(n-1))  |шаг|       оценка ошибки\n";
    for (int n = 1; n <= 100; ++n) {
        double next = g(x);
        if (!(next >= 0 && next <= 2))
            throw runtime_error("Выход за границы отрезка.");
        double step = abs(next - x);
        double bound = q / (1 - q) * step;
        cout << setw(2) << n << setw(15) << x
             << setw(15) << next << setw(15) << step
             << setw(15) << bound << '\n';
        if (bound <= eps) return next;
        x = next;
    }
    throw runtime_error("Превышен лимит итераций.");
}

// Вычисляет производную F для метода Ньютона.
double derivative(double x) {
    return 0.75 * x * x + 1;
}

// Уточняет корень по формуле Ньютона x − f(x) / f′(x).
double newton(double (*f)(double), double (*df)(double),
              double x, double eps) {
    if (!f || !df || !(eps > 0) || !isfinite(eps))
        throw invalid_argument("Проверьте параметры Ньютона.");
    cout << " n       x           F(x)          F'(x)          next          |шаг|\n";
    for (int n = 1; n <= 100; ++n) {
        double y = f(x);
        double slope = df(x);
        if (abs(slope) < 1e-14)
            throw runtime_error("Производная близка к нулю.");
        double next = x - y / slope;
        double step = abs(next - x);
        cout << setw(2) << n << setw(15) << x
             << setw(15) << y << setw(15) << slope
             << setw(15) << next << setw(15) << step << '\n';
        if (step < eps && abs(f(next)) < eps) return next;
        x = next;
    }
    throw runtime_error("Ньютон не сошёлся за 100 шагов.");
}

// Определяет выпуклость графика для выбора начальной точки.
double secondDerivative(double x) {
    return 1.5 * x;
}

// Делит отрезок пополам и оставляет половину с корнем.
double bisect(double (*f)(double), double a, double b, double eps) {
    if (!f || !(a < b) || !(eps > 0) || !isfinite(eps))
        throw invalid_argument("Проверьте отрезок и точность.");
    double fa = f(a), fb = f(b);
    if (fa == 0) return a;
    if (fb == 0) return b;
    if ((fa < 0) == (fb < 0))
        throw invalid_argument("На концах одинаковые знаки.");
    cout << " n       a              b              c            F(c)       F(a)F(c)  Оставить  Отбросить\n";
    for (int n = 1; b - a >= eps; ++n) {
        double c = a + (b - a) / 2;
        if (c == a || c == b)
            throw runtime_error("Недостаточно точности double.");
        double fc = f(c);
        cout << setw(2) << n << setw(15) << a
             << setw(15) << b << setw(15) << c
             << setw(15) << fc;
        if (fc == 0) {
            cout << "  корень\n";
            return c;
        }
        if ((fa < 0) != (fc < 0)) {
            b = c;
            cout << "    < 0     [a,c]     [c,b]\n";
        } else {
            a = c;
            fa = fc;
            cout << "    > 0     [c,b]     [a,c]\n";
        }
    }
    cout << "Последний отрезок [" << a << ", " << b << "]\n";
    return a + (b - a) / 2;
}

// Выводит найденный корень и значение F в этой точке.
void report(double x) {
    cout << "x = " << x << "   F(x) = " << F(x)
         << "   |x - 1.0001| = " << abs(x - 1.0001)
         << "\nОкругление до 4 знаков: " << setprecision(4)
         << x << setprecision(10) << "\n\n";
}

// Запускает три метода и выводит их результаты.
int main() {
    constexpr double eps = 1e-6;
    cout << fixed << setprecision(10)
         << "Вариант 4. 0.25*x^3 + x - 1.2502 = 0, [0, 2], eps = 1e-6\n";
    try {
        cout << "1. Простые итерации\n";
        report(iterate(&phi, 0, eps));
        cout << "2. Метод Ньютона\n";
        constexpr double x0 = 2;
        cout << "F(x0) * F''(x0) = " << F(x0) * secondDerivative(x0)
             << " > 0 при x0 = 2\n";
        report(newton(&F, &derivative, x0, eps));
        cout << "3. Метод половинного деления\n";
        report(bisect(&F, 0, 2, eps));
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
