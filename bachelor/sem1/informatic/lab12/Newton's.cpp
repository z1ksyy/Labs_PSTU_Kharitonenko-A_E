#include <iostream>
#include <cmath>
#include <clocale>

using namespace std;

// Исходная функция f(x)
double f(double x)
{
    return sqrt(1.0 - 0.4 * x * x) - asin(x);
}

// Первая производная f'(x)
double df(double x)
{
    return (-0.4 * x) / sqrt(1.0 - 0.4 * x * x) - 1.0 / sqrt(1.0 - x * x);
}

// Метод Ньютона с пошаговым выводом
double newton(double (*func)(double), double (*deriv)(double), double a, double b, double eps)
{
    // Выбор начального приближения внутри отрезка [0; 1)
    double x_prev = (a + b) / 2.0;
    double x_curr = 0.0;
    double diff = 0.0;
    int step = 0;

    do
    {
        step++;
        double deriv_val = deriv(x_prev);

        // Защита от деления на ноль
        if (fabs(deriv_val) < 1e-12)
        {
            cout << "Ошибка: производная близка к нулю." << endl;
            return x_prev;
        }

        // Вычисление следующего приближения по формуле Ньютона
        x_curr = x_prev - func(x_prev) / deriv_val;
        diff = fabs(x_curr - x_prev);

        // Вывод промежуточных значений текущего шага
        cout << "Шаг " << step << ": x = " << x_curr << ", разница = " << diff << endl;

        x_prev = x_curr;
    }
    while (diff >= eps);

    return x_curr;
}

int main()
{
    setlocale(LC_ALL, ".UTF-8");

    // Отрезок, содержащий корень, и точность по условию варианта
    double a = 0.0;
    double b = 1.0;
    double eps = 1e-6;

    cout << "Отрезок поиска: [" << a << "; " << b << "], точность eps = " << eps << endl << endl;

    // Передача адресов функции и производной через указатели
    double root = newton(&f, &df, a, b, eps);

    cout << endl << "Найденный корень: " << root << endl;

    return 0;
}
