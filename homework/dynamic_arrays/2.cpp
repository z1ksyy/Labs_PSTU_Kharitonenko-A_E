#include <iostream>
#include <cstdlib> // Для функций rand() и srand()
#include <ctime>   // Для функции time()
#include <clocale>
using namespace std;

int main() 
{
    setlocale(LC_ALL, "Russian");
    // Инициализация генератора случайных чисел
    // Используем текущее время, чтобы числа были разными при каждом запуске
    srand(static_cast<unsigned int>(time(0)));

    int size;
    
    // Запрашиваем у пользователя размер массива
    cout << "Введите размер массива: ";
    cin >> size;

    // Проверка на корректность ввода (размер должен быть больше 0)
    if (size <= 0) 
    {
        cout << "Ошибка: размер массива должен быть положительным числом." << endl;
        return 1;
    }

    // Создаение динамического массива случайных чисел (от 1 до 100)
    // Используем оператор new для выделения памяти в куче
    int* arr = new int[size];

    for (int i = 0; i < size; i++) 
    {
        // rand() % (100 - 1 + 1) + 1 => rand() % 100 + 1
        arr[i] = rand() % 100 + 1;
    }

    // Вывод массива на экран
    cout << "Создан массив: ";
    for (int i = 0; i < size; i++) 
    {
        cout << arr[i] << " ";
    }
    cout << endl;

    // Находим и выводим сумму всех элементов массива
    int sum = 0;
    for (int i = 0; i < size; i++) 
    {
        sum += arr[i];
    }
    cout << "Сумма элементов: " << sum << endl;

    // Освобождаение выделенной памяти
    delete[] arr;

    return 0;
}
