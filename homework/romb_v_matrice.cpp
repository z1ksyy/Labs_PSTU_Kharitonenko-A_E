#include <iostream>
#include <vector>
#include <cmath>
#include <clocale>

using namespace std;

int main() 
{
    setlocale(LC_ALL, ".UTF-8");
    int n;
    cout << "Введите размер квадратной матрицы: ";
    cin >> n;

    if (n % 2 == 0) 
    {
        cout << "Ошибка: для ромба нужен нечетный размер." << endl;
        return 1;
    }

    // Используем char, так как будем хранить и цифры, и пробелы
    vector<vector<char>> matrix(n, vector<char>(n));

    // Пользователь вводит элементы матрицы
    cout << "Введите элементы матрицы (" << n * n << " символов/чисел):" << endl;
    for (int i = 0; i < n; ++i) 
    {
        for (int j = 0; j < n; ++j) 
        {
            cin >> matrix[i][j];
        }
    }

    // Замена всех элементов на единицы
    for (int i = 0; i < n; ++i) 
    {
        for (int j = 0; j < n; ++j) 
        {
            matrix[i][j] = '1';
        }
    }

    // Формирование пустого ромба
    int center = n / 2; 

    for (int i = 0; i < n; ++i) 
    {
        for (int j = 0; j < n; ++j) 
        {
            // Расстояние от текущей клетки до центра
            int distY = abs(i - center);
            int distX = abs(j - center);

            // Если мы внутри ромба (<=), ставим пробел
            if (distX + distY <= center) 
            {
                matrix[i][j] = ' ';
            }
        }
    }

    // Вывод результата
    cout << "\nРезультат:" << endl;
    for (int i = 0; i < n; ++i) 
    {
        for (int j = 0; j < n; ++j) 
        {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}
