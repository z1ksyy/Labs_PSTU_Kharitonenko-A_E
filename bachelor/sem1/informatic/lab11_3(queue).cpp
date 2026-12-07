#include <iostream>
#include <windows.h>

using namespace std;


// Структура узла и самой очереди

struct QueueNode 
{
    int data;
    QueueNode* next;
};

struct Queue 
{
    QueueNode* head;
    QueueNode* tail;
    int size;
};

void initQueue(Queue& q) 
{
    q.head = nullptr;
    q.tail = nullptr;
    q.size = 0;
}

bool isEmptyQueue(Queue& q) 
{
    return q.head == nullptr;
}

QueueNode* add_begin1(QueueNode* first, int val) 
{
    QueueNode* p = new QueueNode;
    p->data = val;
    p->next = first;
    return p;
}

void update_queue_tail(Queue& q) 
{
    if (q.head == nullptr) 
    {
        q.tail = nullptr;
        return;
    }
    QueueNode* cur = q.head;
    while (cur->next != nullptr) 
    {
        cur = cur->next;
    }
    q.tail = cur;
}

// Добавление в конец
void enqueue(Queue& q, int value) 
{
    QueueNode* newNode = new QueueNode{value, nullptr};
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

// Извлечение из начала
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
    delete temp;
    q.size--;
}

// Вывод очереди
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

// Добавление в начало очереди
void addToStartQueue(Queue& q, int value) 
{
    q.head = add_begin1(q.head, value);
    update_queue_tail(q);
    q.size++;
}

// Добавление по индексу (0 - начало)
void addAtIndexQueue(Queue& q, int value, int index) 
{
    if (index == 0) 
    {
        addToStartQueue(q, value);
        return;
    }
    QueueNode* temp = q.head;
    for (int i = 0; i < index - 1 && temp; ++i) 
    {
        temp = temp->next;
    }
    if (!temp) 
    {
        enqueue(q, value);
        return;
    }
    QueueNode* newNode = new QueueNode{value, temp->next};
    temp->next = newNode;
    if (newNode->next == nullptr) 
    {
        q.tail = newNode;
    }
    q.size++;
}

// Добавление до заданного
void addBeforeQueue(Queue& q, int target, int value) 
{
    if (isEmptyQueue(q)) 
    {
        return;
    }
    if (q.head->data == target) 
    {
        addToStartQueue(q, value);
        return;
    }
    QueueNode* temp = q.head;
    while (temp->next && temp->next->data != target) 
    {
        temp = temp->next;
    }
    if (temp->next) 
    {
        temp->next = new QueueNode{value, temp->next};
        q.size++;
    }
}

// Добавление после заданного
void addAfterQueue(Queue& q, int target, int value) 
{
    QueueNode* temp = q.head;
    while (temp && temp->data != target) 
    {
        temp = temp->next;
    }
    if (temp) 
    {
        QueueNode* newNode = new QueueNode{value, temp->next};
        temp->next = newNode;
        if (newNode->next == nullptr) 
        {
            q.tail = newNode;
        }
        q.size++;
    }
}

// Удаление K элементов с индекса
void deleteKQueue(Queue& q, int index, int k) 
{
    if (isEmptyQueue(q)) 
    {
        return;
    }
    if (index == 0) 
    {
        for (int i = 0; i < k && q.head; ++i) 
        {
            dequeue(q);
        }
        return;
    }
    QueueNode* temp = q.head;
    for (int i = 0; i < index - 1 && temp; ++i) 
    {
        temp = temp->next;
    }
    if (!temp) 
    {
        return;
    }
    for (int i = 0; i < k && temp->next; ++i) 
    {
        QueueNode* toDelete = temp->next;
        temp->next = toDelete->next;
        if (toDelete == q.tail) 
        {
            q.tail = temp;
        }
        delete toDelete;
        q.size--;
    }
}

// Добавление K элементов с индекса
void addKQueue(Queue& q, int index, int k) 
{
    for (int i = 0; i < k; i++) 
    {
        int val;
        cout << "Введите значение для " << i + 1 << "-го элемента: ";
        cin >> val;
        addAtIndexQueue(q, val, index);
    }
}

// Сортировка очереди методом вставки
void sortQueue(Queue& q, bool ascending) 
{
    if (isEmptyQueue(q)) 
    {
        return;
    }

    Queue sortedQ;
    initQueue(sortedQ);

    // Извлекаем элементы из исходной очереди
    while (!isEmptyQueue(q)) 
    {
        int current = q.head->data;
        dequeue(q); // Достаем из начала

        // Ищем место для вставки текущего элемента во временную очередь
        while (!isEmptyQueue(sortedQ) && (ascending ? sortedQ.tail->data > current : sortedQ.tail->data < current)) 
        {
            enqueue(q, sortedQ.head->data); // Возвращаем "неправильные" элементы в исходную
            dequeue(sortedQ);
        }
        
        // Вставляем текущий элемент в sortedQ
        enqueue(sortedQ, current);

        // Возвращаем отложенные элементы обратно в sortedQ
        while (!isEmptyQueue(q)) 
        {
            enqueue(sortedQ, q.head->data);
            dequeue(q);
        }
    }

    // Перекладываем готовый результат обратно в исходную очередь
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

    int val, idx, k, target;

    Queue q;
    initQueue(q);

    // Создание
    cout << "Создание очереди" << endl;
    cout << "Введите 3 элемента:" << endl;
    for (int i = 0; i < 3; i++) 
    {
        cout << "Элемент " << i + 1 << ": "; 
        cin >> val;
        enqueue(q, val);
    }
    printQueue(q);

    // Добавление
    cout << "\nДобавление элементов" << endl;
    cout << "Введите значение для добавления в НАЧАЛО: "; 
    cin >> val;
    addToStartQueue(q, val);
    printQueue(q);

    cout << "Введите значение для добавления в КОНЕЦ: "; 
    cin >> val;
    enqueue(q, val);
    printQueue(q);

    cout << "Введите значение и ИНДЕКС: "; 
    cin >> val >> idx;
    addAtIndexQueue(q, val, idx);
    printQueue(q);

    // Добавление до/после
    cout << "\nДобавление до/после заданного" << endl;
    cout << "Введите ЗАДАННЫЙ элемент: "; 
    cin >> target;
    cout << "Введите значение ДО него: "; 
    cin >> val;
    addBeforeQueue(q, target, val);
    printQueue(q);

    cout << "Введите значение ПОСЛЕ него: "; 
    cin >> val;
    addAfterQueue(q, target, val);
    printQueue(q);

    // Удаление K элементов
    cout << "\nПункт 4: Удаление K элементов с индекса" << endl;
    cout << "Введите ИНДЕКС и КОЛИЧЕСТВО: "; 
    cin >> idx >> k;
    deleteKQueue(q, idx, k);
    printQueue(q);

    // Добавление K элементов
    cout << "\nДобавление K элементов с индекса" << endl;
    cout << "Введите ИНДЕКС и КОЛИЧЕСТВО: "; 
    cin >> idx >> k;
    addKQueue(q, idx, k);
    printQueue(q);

    // Сортировка
    cout << "\nСортировка" << endl;
    cout << "1 - по возрастанию, 0 - по убыванию: "; 
    cin >> val;
    sortQueue(q, val == 1);
    printQueue(q);

    // Удаление
    clearQueue(q);
    cout << "Очередь после очистки: "; 
    printQueue(q);

    cout << "\nПрограмма завершена успешно." << endl;
    return 0;
}
