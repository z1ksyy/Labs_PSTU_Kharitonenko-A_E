#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <windows.h>

using namespace std;

// Функция для создания файла F1
void createF1(const string& filename) 
{
    ofstream file(filename);
    if (!file.is_open()) 
    {
        cerr << "Ошибка: не удалось создать файл F1." << endl;
        return;
    }

    int n;
    cout << "Введите количество строк (не менее 10): ";
    cin >> n;
    if (n < 10) 
        n = 10; // Пользователь в любом случае введет минимум 10 строк
    cin.ignore(); // Очистка буфера после ввода количества строк

    cout << "Введите текст:" << endl;
    for (int i = 0; i < n; ++i) 
    {
        string line;
        getline(cin, line);
        file << line << endl;
    }
    file.close();
    cout << "Файл F1 успешно создан." << endl;
}

// Функция копирования строк в F2
void copyLines(const string& fileF1, const string& fileF2) 
{
    ifstream in(fileF1);
    ofstream out(fileF2);
    
    if (!in.is_open() || !out.is_open()) 
    {
        cerr << "Ошибка: не удалось открыть файлы для обработки." << endl;
        return;
    }

    string line;
    bool isFirstLine = true;
    string firstWord = "";

    while (getline(in, line)) 
    {
        if (line.empty()) 
            continue; // Пропуск пустых строк

        stringstream ss(line);
        string word;
        ss >> word; // Извлекаем первое слово строки

        if (isFirstLine) 
        {
            firstWord = word; // Запоминаем первое слово первой строки
            out << line << endl; // Первую строку всегда записываем, так как она совпадает сама с собой
            isFirstLine = false;
        } else 
        {
            // Ищем, есть ли в строке слово, совпадающее с первым словом
            stringstream ssCheck(line);
            string currentWord;
            bool found = false;
            while (ssCheck >> currentWord) 
            {
                if (currentWord == firstWord) 
                {
                    found = true;
                    break;
                }
            }
            if (found) 
            {
                out << line << endl;
            }
        }
    }
    in.close();
    out.close();
    cout << "Результат записан в файл F2." << endl;
}

// Функция подсчета согласных в последней строке F2
void countInLastLine(const string& filename) 
{
    ifstream file(filename);
    if (!file.is_open()) 
    {
        cerr << "Ошибка: не удалось открыть файл F2 для чтения." << endl;
        return;
    }

    string line, lastLine;
    while (getline(file, line)) 
    {
        if (!line.empty()) 
        {
            lastLine = line; // Каждый раз перезаписываем, в итоге останется последняя непустая
        }
    }
    file.close();

    if (lastLine.empty()) 
    {
        cout << "Файл F2 пуст или содержит только пустые строки." << endl;
        return;
    }

    int count = 0;
    // Перечисляем все согласные в нижнем и верхнем регистре (русские и английские)
    string lowerCons = "бвгджзйклмнпрстфхцчшщbcdfghjklmnpqrstvwxyz";
    string upperCons = "БВГДЖЗЙКЛМНПРСТФХЦЧШЩBCDFGHJKLMNPQRSTVWXYZ";

    for (char c : lastLine) 
    {
        // Проверяем, есть ли символ в одной из строк
        if (lowerCons.find(c) != string::npos || upperCons.find(c) != string::npos) 
        {
            count++;
        }
    }

    cout << "Последняя строка в F2: \"" << lastLine << "\"" << endl;
    cout << "Количество согласных букв в ней: " << count << endl;
}

// Функция для вывода содержимого файла
void printFile(const string& filename) 
{
    ifstream file(filename);
    if (!file.is_open()) 
        return;
    string line;
    while (getline(file, line)) 
    {
        cout << line << endl;
    }
    file.close();
}

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string f1 = "F1.txt";
    string f2 = "F2.txt";

    // Создание F1
    createF1(f1);
    
    cout << endl << "Содержимое F1:" << endl;
    printFile(f1);

    // Копирование в F2
    copyLines(f1, f2);
    
    cout << endl << "Содержимое F2:" << endl;
    printFile(f2);

    // Подсчет согласных в последней строке F2
    cout << endl;
    countInLastLine(f2);

    return 0;
}
