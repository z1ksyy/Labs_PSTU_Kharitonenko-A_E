#include <iostream>
#include <clocale>

using namespace std;

int main() 
{
  setlocale(LC_ALL, "Russian")
    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    // Создаение динамического массива
    int* arr = new int[n];

    cout << "Введите элементы массива:" << endl;
    for (int i = 0; i < n; ++i) {
        cin >> *(arr + i); // Использование арифметики указателей для ввода
    }

    // Замена элементов
    for (int i = 0; i < n; ++i) 
    {
        // Проверка на четность
        if (*(arr + i) % 2 == 0) 
        {
            if (i == 0 || i == n - 1)
            {
                // Если элемент первый или последний, заменяем на 0
                *(arr + i) = 0;
            } else 
            {
                // Иначе заменяем на сумму предыдущего и следующего
                *(arr + i) = *(arr + i - 1) + *(arr + i + 1);
            }
        }
    }

    // Вывод массива на экран
    cout << "Массив после замены: ";
    for (int i = 0; i < n; ++i) 
    {
        cout << *(arr + i) << " ";
    }
    cout << endl;

    // Освобождение выделенной памяти
    delete[] arr;

    return 0;
}
