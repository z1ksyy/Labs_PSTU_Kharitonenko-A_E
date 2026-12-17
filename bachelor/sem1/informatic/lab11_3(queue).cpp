#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>
#include <cstring>

using namespace std;

// Структура узла и самой очереди
struct QueueNode 
{
    char* data;
    QueueNode* next;
};

struct Queue 
{
    QueueNode* head;
    QueueNode* tail;
    int size;
};

// Инициализация очереди
void initQueue(Queue& q) 
{
    q.head = nullptr;
    q.tail = nullptr;
    q.size = 0;
}

// Проверка очереди на пустоту
bool isEmptyQueue(Queue& q) 
{
    return q.head == nullptr;
}

// Добавление в конец очереди (базовая операция enqueue)
void enqueue(Queue& q, const char* value) 
{
    QueueNode* newNode = new QueueNode;
    newNode->data = new char[strlen(value) + 1];
    strcpy(newNode->data, value);
    newNode->next = nullptr;

    if (isEmptyQueue(q)) 
    {
        q.head = newNode;
        q.tail = newNode;
    } 
    else 
    {
        q.tail->next = newNode;
        q.tail = newNode;
    }
    q.size++;
}

// Извлечение из начала очереди (базовая операция dequeue)
void dequeue(Queue& q) 
{
    if (isEmptyQueue(q)) 
    {
        return;
    }
    QueueNode* temp = q.head;
    q.head = q.head->next;
    if (q.head == nullptr) 
    {
        q.tail = nullptr;
    }
    delete[] temp->data;
    delete temp;
    q.size--;
}

// Вывод очереди на экран
void printQueue(Queue& q) 
{
    if (isEmptyQueue(q)) 
    {
        cout << "Очередь пуста." << endl;
        return;
    }
    QueueNode* temp = q.head;
    cout << "Очередь (начало слева): ";
    while (temp) 
    {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

// Очистка очереди
void clearQueue(Queue& q) 
{
    while (!isEmptyQueue(q)) 
    {
        dequeue(q);
    }
}

// Добавление в начало очереди (через вспомогательную очередь)
void addToStartQueue(Queue& q, const char* value) 
{
    Queue temp;
    initQueue(temp);

    while (!isEmptyQueue(q)) 
    {
        enqueue(temp, q.head->data);
        dequeue(q);
    }

    enqueue(q, value);

    while (!isEmptyQueue(temp)) 
    {
        enqueue(q, temp.head->data);
        dequeue(temp);
    }
}

// Добавление по индексу (0 - начало) через очередь
void addAtIndexQueue(Queue& q, const char* value, int index) 
{
    if (index < 0 || index > q.size) 
    {
        return;
    }

    Queue temp;
    initQueue(temp);
    int currentIndex = 0;

    while (!isEmptyQueue(q) && currentIndex < index) 
    {
        enqueue(temp, q.head->data);
        dequeue(q);
        currentIndex++;
    }

    enqueue(temp, value);

    while (!isEmptyQueue(q)) 
    {
        enqueue(temp, q.head->data);
        dequeue(q);
    }

    while (!isEmptyQueue(temp)) 
    {
        enqueue(q, temp.head->data);
        dequeue(temp);
    }
}

// Добавление до заданного элемента (через очередь)
void addBeforeQueue(Queue& q, const char* target, const char* value) 
{
    if (isEmptyQueue(q)) 
    {
        return;
    }

    Queue temp;
    initQueue(temp);
    bool found = false;

    while (!isEmptyQueue(q)) 
    {
        if (strcmp(q.head->data, target) == 0 && !found) 
        {
            enqueue(temp, value);
            found = true;
        }
        enqueue(temp, q.head->data);
        dequeue(q);
    }

    while (!isEmptyQueue(temp)) 
    {
        enqueue(q, temp.head->data);
        dequeue(temp);
    }
}

// Добавление после заданного элемента (через очередь)
void addAfterQueue(Queue& q, const char* target, const char* value) 
{
    if (isEmptyQueue(q)) 
    {
        return;
    }

    Queue temp;
    initQueue(temp);
    bool found = false;

    while (!isEmptyQueue(q)) 
    {
        bool isTarget = (strcmp(q.head->data, target) == 0 && !found);
        enqueue(temp, q.head->data);
        dequeue(q);

        if (isTarget) 
        {
            enqueue(temp, value);
            found = true;
        }
    }

    while (!isEmptyQueue(temp)) 
    {
        enqueue(q, temp.head->data);
        dequeue(temp);
    }
}
// Удаление элементов перед и после элемента с заданным ключом (через очередь)
void deleteBeforeAndAfterQueue(Queue& q, const char* target) 
{
    if (isEmptyQueue(q)) 
    {
        return;
    }

    Queue temp;
    initQueue(temp);
    char prev[256];
    bool hasPrev = false;
    bool found = false;

    while (!isEmptyQueue(q)) 
    {
        if (!found && strcmp(q.head->data, target) == 0) 
        {
            found = true;
            // Предыдущий элемент (prev) не переносим в temp — он удаляется
            hasPrev = false;

            // Сохраняем сам найденный элемент
            enqueue(temp, q.head->data);
            dequeue(q);

            // Если после него есть следующий элемент — извлекаем и удаляем его
            if (!isEmptyQueue(q)) 
            {
                dequeue(q);
            }
        } 
        else 
        {
            if (hasPrev) 
            {
                enqueue(temp, prev);
            }
            strcpy(prev, q.head->data);
            hasPrev = true;
            dequeue(q);
        }
    }

    if (hasPrev) 
    {
        enqueue(temp, prev);
    }

    if (!found) 
    {
        cout << "Элемент с ключом \"" << target << "\" не найден." << endl;
    }

    while (!isEmptyQueue(temp)) 
    {
        enqueue(q, temp.head->data);
        dequeue(temp);
    }
}

// Добавление K элементов в начало очереди
void addKToStartQueue(Queue& q, int k) 
{
    char buffer[256];
    for (int i = 0; i < k; i++) 
    {
        cout << "Введите строку для " << i + 1 << "-го элемента в начало: ";
        cin >> buffer;
        addToStartQueue(q, buffer);
    }
}

// Добавление K элементов в конец очереди
void addKToEndQueue(Queue& q, int k) 
{
    char buffer[256];
    for (int i = 0; i < k; i++) 
    {
        cout << "Введите строку для " << i + 1 << "-го элемента в конец: ";
        cin >> buffer;
        enqueue(q, buffer);
    }
}

// Удаление K элементов начиная с заданного индекса (0 - начало) через очередь
void deleteKQueue(Queue& q, int index, int k) 
{
    if (isEmptyQueue(q) || index < 0 || k <= 0) 
    {
        return;
    }

    Queue temp;
    initQueue(temp);
    int currentIndex = 0;

    while (!isEmptyQueue(q)) 
    {
        if (currentIndex >= index && currentIndex < index + k) 
        {
            dequeue(q);
        } 
        else 
        {
            enqueue(temp, q.head->data);
            dequeue(q);
        }
        currentIndex++;
    }

    while (!isEmptyQueue(temp)) 
    {
        enqueue(q, temp.head->data);
        dequeue(temp);
    }
}

// Добавление K элементов начиная с заданного индекса (0 - начало)
void addKQueue(Queue& q, int index, int k) 
{
    char buffer[256];
    for (int i = 0; i < k; i++) 
    {
        cout << "Введите строку для " << i + 1 << "-го нового элемента: ";
        cin >> buffer;
        addAtIndexQueue(q, buffer, index + i);
    }
}

// Сортировка очереди методом вставки по алфавиту (пошаговая)
void sortQueue(Queue& q) 
{
    if (isEmptyQueue(q) || q.head->next == nullptr) 
    {
        return;
    }

    Queue sortedQ;
    initQueue(sortedQ);
    int step = 1;
    char current[256];

    while (!isEmptyQueue(q)) 
    {
        strcpy(current, q.head->data);
        dequeue(q);

        int remaining = sortedQ.size;
        while (remaining > 0 && strcmp(sortedQ.head->data, current) < 0) 
        {
            enqueue(sortedQ, sortedQ.head->data);
            dequeue(sortedQ);
            remaining--;
        }

        enqueue(sortedQ, current);

        while (remaining > 0) 
        {
            enqueue(sortedQ, sortedQ.head->data);
            dequeue(sortedQ);
            remaining--;
        }

        cout << "Шаг " << step++ << " (вставлен элемент \"" << current << "\"):" << endl;
        cout << "  Отсортированная очередь: ";
        printQueue(sortedQ);
        cout << "  Оставшаяся очередь:      ";
        printQueue(q);
    }

    while (!isEmptyQueue(sortedQ)) 
    {
        enqueue(q, sortedQ.head->data);
        dequeue(sortedQ);
    }
}

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char val[256], target[256];
    int n, idx, k;

    Queue q;
    initQueue(q);

    // Создание очереди
    cout << "Создание очереди" << endl;
    cout << "Введите количество элементов для начального заполнения: ";
    cin >> n;
    for (int i = 0; i < n; i++) 
    {
        cout << "Элемент " << i + 1 << ": "; 
        cin >> val;
        enqueue(q, val);
    }
    printQueue(q);

    // Удаление элементов перед и после заданного ключа
    cout << "\nУдаление элементов перед и после заданного ключа" << endl;
    cout << "Введите заданный ключ (строку): "; 
    cin >> target;
    deleteBeforeAndAfterQueue(q, target);
    printQueue(q);

    // Добавление по K элементов в начало и в конец очереди
    cout << "\nДобавление по K элементов в начало и в конец" << endl;
    cout << "Введите количество элементов K: "; 
    cin >> k;
    addKToStartQueue(q, k);
    cout << "После добавления в начало: ";
    printQueue(q);

    addKToEndQueue(q, k);
    cout << "После добавления в конец: ";
    printQueue(q);

    // Добавление элементов в начало, конец и по индексу (с 0)
    cout << "\nДобавление элементов (начало, конец, индекс с 0)" << endl;
    cout << "Введите строку для добавления в НАЧАЛО: "; 
    cin >> val;
    addToStartQueue(q, val);
    printQueue(q);

    cout << "Введите строку для добавления в КОНЕЦ: "; 
    cin >> val;
    enqueue(q, val);
    printQueue(q);

    cout << "Введите строку и ИНДЕКС (с 0): "; 
    cin >> val >> idx;
    addAtIndexQueue(q, val, idx);
    printQueue(q);

    // Добавление до и после заданного элемента
    cout << "\nДобавление до и после заданного" << endl;
    cout << "Введите ЗАДАННЫЙ элемент: "; 
    cin >> target;
    cout << "Введите строку ДО него: "; 
    cin >> val;
    addBeforeQueue(q, target, val);
    printQueue(q);

    cout << "Введите строку ПОСЛЕ него: "; 
    cin >> val;
    addAfterQueue(q, target, val);
    printQueue(q);

    // Удаление и добавление K элементов по индексу (с 0)
    cout << "\nУдаление K элементов с индекса (с 0)" << endl;
    cout << "Введите ИНДЕКС (с 0) и КОЛИЧЕСТВО: "; 
    cin >> idx >> k;
    deleteKQueue(q, idx, k);
    printQueue(q);

    cout << "\nДобавление K элементов с индекса (с 0)" << endl;
    cout << "Введите ИНДЕКС (с 0) и КОЛИЧЕСТВО: "; 
    cin >> idx >> k;
    addKQueue(q, idx, k);
    printQueue(q);

    // Сортировка по алфавиту
    cout << "\nСортировка очереди по алфавиту" << endl;
    sortQueue(q);
    cout << "Отсортированная очередь: ";
    printQueue(q);

    // Очистка
    clearQueue(q);
    cout << "\nОчередь после очистки: "; 
    printQueue(q);

    cout << "\nПрограмма завершена успешно." << endl;
    return 0;
}
