#include <iostream>
#include <cmath>
#include <clocale>

using namespace std;

// Исходное уравнение f(x) = sqrt(1 - 0.4 * x^2) - arcsin(x)
double f(double x)
{
    return sqrt(1 - 0.4 * x * x) - asin(x);
}

// Метод половинного деления с передачей уравнения через указатель
double g(double (*func)(double), double a, double b, double eps)
{
    double c = 0;

    while (fabs(b - a) >= eps)
    {
        // Вычисление середины текущего отрезка
        c = (a + b) / 2;

        // Проверка попадания в точный корень
        if (func(c) == 0)
        {
            a = c;
            b = c;
        }

        // Выбор половины отрезка со сменой знака функции
        else if (func(a) * func(c) < 0)
        {
            b = c;
        }
        else
        {
            a = c;
        }
    }

    return (a + b) / 2;
}

int main()
{
    setlocale(LC_ALL, ".UTF-8");

    // Отрезок, содержащий корень, и точность по условию
    double a = 0;
    double b = 1;
    double eps = 1e-6;

    cout << "Отрезок: [" << a << "; " << b << "], точность eps = " << eps << endl;

    // Проверка наличия корня на отрезке [0; 1]
    if (f(a) * f(b) >= 0)
    {
        cout << "Ошибка: на отрезке нет смены знака функции." << endl;
        return 1;
    }

    // Передача адреса функции equation через указатель
    double root = g(&f, a, b, eps);

    cout << "Найденный корень: " << root << endl;

    return 0;
}
