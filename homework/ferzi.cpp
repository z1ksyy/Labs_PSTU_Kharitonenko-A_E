#include <iostream>

using namespace std;

const int size_arr = 8;
int arr[size_arr][size_arr]{};
int attempt = 0;

// Вывод текущей расстановки ферзей на доске в консоль
void show()
{
    for (int i = 0; i < size_arr; i++)
    {
        for (int j = 0; j < size_arr; j++)
        {
            if (arr[i][j])
            {
                cout << "F ";
            }
            else
            {
                cout << ". ";
            }
        }
        cout << endl;
    }
}

// Проверка, не находится ли клетка (row, col) под боем других ферзей
bool check(int row, int col)
{
    // Проверка вертикали выше текущей строки
    for (int i = 0; i < row; i++)
    {
        if (arr[i][col])
        {
            return false;
        }
    }

    // Проверка левой верхней диагонали
    for (int i = 1; row - i >= 0 && col - i >= 0; i++)
    {
        if (arr[row - i][col - i])
        {
            return false;
        }
    }

    // Проверка правой верхней диагонали
    for (int i = 1; row - i >= 0 && col + i < size_arr; i++)
    {
        if (arr[row - i][col + i])
        {
            return false;
        }
    }

    return true;
}

// Рекурсивный поиск допустимой расстановки ферзей
void game(int row)
{
    // Остановка поиска после нахождения первого подходящего варианта
    if (attempt >= 1)
    {
        return;
    }

    // Базис рекурсии: все 8 ферзей успешно расставлены по строкам
    if (row == size_arr)
    {
        cout << "№" << ++attempt << endl << endl;
        show();
        cout << endl;
        return;
    }

    // Проверка, не поставил ли пользователь ферзя в текущую строку заранее
    for (int col = 0; col < size_arr; col++)
    {
        if (arr[row][col] == 1)
        {
            if (check(row, col))
            {
                game(row + 1);
            }
            return;
        }
    }

    // Перебор столбцов в текущей строке для установки нового ферзя
    for (int col = 0; col < size_arr; col++)
    {
        if (check(row, col))
        {
            // Установка ферзя и переход к следующей строке
            arr[row][col] = 1;
            game(row + 1);

            // Снятие ферзя при возврате из рекурсии (откат)
            arr[row][col] = 0;
        }
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF-8");

    int start_row = 0;
    int start_col = 0;

    cout << "Введите номер строки для установки первого ферзя (от 1 до 8): ";
    cin >> start_row;

    cout << "Введите номер столбца для установки первого ферзя (от 1 до 8): ";
    cin >> start_col;

    // Проверка корректности введенных номеров
    if (start_row < 1 || start_row > 8 || start_col < 1 || start_col > 8)
    {
        cout << "Ошибка: номера строки и столбца должны быть от 1 до 8." << endl;
        return 1;
    }

    // Установка первого ферзя с переводом порядкового номера в индекс массива
    arr[start_row - 1][start_col - 1] = 1;

    cout << endl << "Начальное положение на доске:" << endl << endl;
    show();
    cout << endl;

    // Запуск рекурсивного поиска начиная с нулевой строки
    game(0);

    return 0;
}
