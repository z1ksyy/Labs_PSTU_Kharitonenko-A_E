#include <iostream>
#include <cmath>

using namespace std;

// Преобразованная функция phi(x) = sin(sqrt(1 - 0.4 * x^2))
double phi(double x)
{
    return sin(sqrt(1 - 0.4 * x * x));
}

// Метод простых итераций с передачей функции phi(x) через указатель
double f(double (*iter_func)(double), double a, double b, double eps)
{
    // Начальное приближение берется как середина отрезка [0; 1]
    double x_prev = (a + b) / 2;
    double x_curr = 0;
    double diff = 0;

    do
    {
        // Вычисление следующего приближения
        x_curr = iter_func(x_prev);
        diff = fabs(x_curr - x_prev);
        x_prev = x_curr;
    }
    while (diff >= eps);

    return x_curr;
}

int main()
{
    setlocale(LC_ALL, ".UTF-8");

    // Отрезок, содержащий корень, и точность по условию варианта
    double a = 0;
    double b = 1;
    double eps = 1e-6;

    cout << "Отрезок поиска: [" << a << "; " << b << "], точность eps = " << eps << endl;

    // Передача адреса функции phi через указатель
    double root = f(&phi, a, b, eps);

    cout << "Найденный корень: " << root << endl;

    return 0;
}
