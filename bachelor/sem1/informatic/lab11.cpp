#include <iostream>
#include <windows.h>

using namespace std;

// Узел однонаправленного списка
struct Node1 
{
    int data;
    Node1* next;
};

// Узел двунаправленного списка
struct Node2 
{
    int data;
    Node2* next;
    Node2* prev;
};


// Функции для однонаправленного списка


// Добавление в начало
Node1* addToStart1(Node1* head, int value) 
{
    return new Node1{value, head};
}

// Добавление в конец
Node1* addToEnd1(Node1* head, int value) 
{
    Node1* newNode = new Node1{value, nullptr};
    if (!head) 
    {
        return newNode;
    }
    Node1* temp = head;
    while (temp->next) 
    {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

// Добавление по индексу (0 - начало)
Node1* addAtIndex1(Node1* head, int value, int index) 
{
    if (index == 0) 
    {
        return addToStart1(head, value);
    }
    Node1* temp = head;
    for (int i = 0; i < index - 1 && temp; ++i) 
    {
        temp = temp->next;
    }
    if (!temp) 
    {
        return head;
    }
    Node1* newNode = new Node1{value, temp->next};
    temp->next = newNode;
    return head;
}

// Добавление перед заданным элементом (по значению)
Node1* addBefore1(Node1* head, int target, int value) 
{
    if (!head) 
    {
        return head;
    }
    if (head->data == target) 
    {
        return addToStart1(head, value);
    }
    Node1* temp = head;
    while (temp->next && temp->next->data != target) 
    {
        temp = temp->next;
    }
    if (temp->next) 
    {
        temp->next = new Node1{value, temp->next};
    }
    return head;
}

// Добавление после заданного элемента (по значению)
Node1* addAfter1(Node1* head, int target, int value) 
{
    Node1* temp = head;
    while (temp && temp->data != target) 
    {
        temp = temp->next;
    }
    if (temp) 
    {
        temp->next = new Node1{value, temp->next};
    }
    return head;
}

// Удаление K элементов с заданного индекса
Node1* deleteK1(Node1* head, int index, int k) 
{
    if (!head) 
    {
        return nullptr;
    }
    if (index == 0) 
    {
        for (int i = 0; i < k && head; ++i) 
        {
            Node1* temp = head;
            head = head->next;
            delete temp;
        }
        return head;
    }
    Node1* temp = head;
    for (int i = 0; i < index - 1 && temp; ++i) 
    {
        temp = temp->next;
    }
    if (!temp) 
    {
        return head;
    }
    for (int i = 0; i < k && temp->next; ++i) 
    {
        Node1* toDelete = temp->next;
        temp->next = toDelete->next;
        delete toDelete;
    }
    return head;
}

// Добавление K элементов с заданного индекса
Node1* addK1(Node1* head, int index, int k) 
{
    for (int i = 0; i < k; ++i) 
    {
        int val;
        cout << "Введите значение для " << i + 1 << "-го нового элемента: ";
        cin >> val;
        head = addAtIndex1(head, val, index); 
    }
    return head;
}

// Вывод списка на экран
void printList1(Node1* head) 
{
    if (!head) 
    {
        cout << "Список пуст." << endl;
        return;
    }
    Node1* temp = head;
    while (temp) 
    {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

// Сортировка методом вставки по возрастанию (пошаговая)
Node1* sortList1(Node1* head) 
{
    if (!head || !head->next) 
    {
        return head;
    }

    Node1* sorted = nullptr;
    Node1* current = head;
    int step = 1;
    
    while (current) 
    {
        Node1* next = current->next;
        int insertedVal = current->data;

        if (!sorted || current->data < sorted->data) 
        {
            current->next = sorted;
            sorted = current;
        } 
        else 
        {
            Node1* temp = sorted;
            while (temp->next && temp->next->data < current->data) 
            {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }

        current = next;

        cout << "Шаг " << step++ << " (вставлен элемент " << insertedVal << "):" << endl;
        cout << "  Отсортированная часть: ";
        printList1(sorted);
        cout << "  Оставшаяся часть:      ";
        printList1(current);
    }

    return sorted;
}

// Удаление всего списка
void deleteList1(Node1*& head) 
{
    while (head) 
    {
        Node1* temp = head;
        head = head->next;
        delete temp;
    }
}


// Функции для двунаправленного списка


// Добавление в начало
Node2* addToStart2(Node2* head, int value) 
{
    Node2* newNode = new Node2{value, head, nullptr};
    if (head) 
    {
        head->prev = newNode;
    }
    return newNode;
}

// Добавление в конец
Node2* addToEnd2(Node2* head, int value) 
{
    Node2* newNode = new Node2{value, nullptr, nullptr};
    if (!head) 
    {
        return newNode;
    }
    Node2* temp = head;
    while (temp->next) 
    {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;
    return head;
}

// Добавление по индексу (0 - начало)
Node2* addAtIndex2(Node2* head, int value, int index) 
{
    if (index == 0) 
    {
        return addToStart2(head, value);
    }
    Node2* temp = head;
    for (int i = 0; i < index - 1 && temp; ++i) 
    {
        temp = temp->next;
    }
    if (!temp) 
    {
        return head;
    }
    Node2* newNode = new Node2{value, temp->next, temp};
    if (temp->next) 
    {
        temp->next->prev = newNode;
    }
    temp->next = newNode;
    return head;
}

// Добавление перед заданным элементом (по значению)
Node2* addBefore2(Node2* head, int target, int value) 
{
    Node2* temp = head;
    while (temp && temp->data != target) 
    {
        temp = temp->next;
    }
    if (!temp) 
    {
        return head;
    }
    Node2* newNode = new Node2{value, temp, temp->prev};
    if (temp->prev) 
    {
        temp->prev->next = newNode;
    } 
    else 
    {
        head = newNode;
    }
    temp->prev = newNode;
    return head;
}

// Добавление после заданного элемента (по значению)
Node2* addAfter2(Node2* head, int target, int value) 
{
    Node2* temp = head;
    while (temp && temp->data != target) 
    {
        temp = temp->next;
    }
    if (temp) 
    {
        Node2* newNode = new Node2{value, temp->next, temp};
        if (temp->next) 
        {
            temp->next->prev = newNode;
        }
        temp->next = newNode;
    }
    return head;
}

// Удаление K элементов с заданного индекса
Node2* deleteK2(Node2* head, int index, int k) 
{
    if (!head) 
    {
        return nullptr;
    }
    Node2* temp = head;
    for (int i = 0; i < index && temp; ++i) 
    {
        temp = temp->next;
    }
    
    for (int i = 0; i < k && temp; ++i) 
    {
        Node2* toDelete = temp;
        if (temp->prev) 
        {
            temp->prev->next = temp->next;
        } 
        else 
        {
            head = temp->next;
        }
        if (temp->next) 
        {
            temp->next->prev = temp->prev;
        }
        temp = temp->next;
        delete toDelete;
    }
    return head;
}

// Добавление K элементов с заданного индекса
Node2* addK2(Node2* head, int index, int k) 
{
    for (int i = 0; i < k; ++i) 
    {
        int val;
        cout << "Введите значение для " << i + 1 << "-го нового элемента: ";
        cin >> val;
        head = addAtIndex2(head, val, index); 
    }
    return head;
}

// Вывод списка (в прямом и обратном порядке)
void printList2(Node2* head) 
{
    if (!head) 
    { 
        cout << "Список пуст." << endl; 
        return; 
    }
    Node2* temp = head;
    cout << "Прямой: ";
    while (temp->next) 
    { 
        cout << temp->data << " <-> "; 
        temp = temp->next; 
    }
    cout << temp->data << endl;
    
    cout << "Обратный: ";
    while (temp) 
    {
        cout << temp->data;
        if (temp->prev) 
        {
            cout << " <-> ";
        }
        temp = temp->prev;
    }
    cout << endl;
}

// Сортировка методом вставки для двунаправленного списка по возрастанию (пошаговая)
Node2* sortList2(Node2* head) 
{
    if (!head || !head->next) 
    {
        return head;
    }

    Node2* sorted = nullptr;
    Node2* current = head;
    int step = 1;

    while (current) 
    {
        Node2* next = current->next;
        int insertedVal = current->data;

        current->prev = nullptr;
        current->next = nullptr;

        if (!sorted || current->data < sorted->data) 
        {
            current->next = sorted;
            if (sorted) 
            {
                sorted->prev = current;
            }
            sorted = current;
        } 
        else 
        {
            Node2* temp = sorted;
            while (temp->next && temp->next->data < current->data) 
            {
                temp = temp->next;
            }
            current->next = temp->next;
            if (temp->next) 
            {
                temp->next->prev = current;
            }
            temp->next = current;
            current->prev = temp;
        }

        current = next;

        cout << "Шаг " << step++ << " (вставлен элемент " << insertedVal << "):" << endl;
        cout << "  Отсортированная часть:" << endl;
        printList2(sorted);
        cout << "  Оставшаяся часть:" << endl;
        printList2(current);
    }

    return sorted;
}

// Удаление всего списка
void deleteList2(Node2*& head) 
{
    while (head) 
    {
        Node2* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int val, idx, k, target;

    // Однонаправленный список

    cout << "РАБОТА С ОДНОНАПРАВЛЕННЫМ СПИСКОМ" << endl;

    Node1* head1 = nullptr;

    // Создание
    cout << "\nСоздание списка" << endl;
    cout << "Введите 3 элемента для начального заполнения списка:" << endl;
    for (int i = 0; i < 3; i++) 
    {
        cout << "Элемент " << i + 1 << ": "; 
        cin >> val;
        head1 = addToEnd1(head1, val);
    }
    cout << "Текущий список: "; 
    printList1(head1);

    // Добавление (начало, конец, индекс)
    cout << "\nДобавление (начало, конец, индекс)" << endl;
    cout << "Введите значение для добавления в НАЧАЛО: "; 
    cin >> val;
    head1 = addToStart1(head1, val);
    cout << "Список: "; 
    printList1(head1);

    cout << "Введите значение для добавления в КОНЕЦ: "; 
    cin >> val;
    head1 = addToEnd1(head1, val);
    cout << "Список: "; 
    printList1(head1);

    cout << "Введите значение и ИНДЕКС для добавления: "; 
    cin >> val >> idx;
    head1 = addAtIndex1(head1, val, idx);
    cout << "Список: "; 
    printList1(head1);

    // Добавление до и после заданного
    cout << "\nДобавление до и после заданного" << endl;
    cout << "Введите заданный элемент: "; 
    cin >> target;
    cout << "Введите значение для добавления ДО него: "; 
    cin >> val;
    head1 = addBefore1(head1, target, val);
    cout << "Список: "; 
    printList1(head1);

    cout << "Введите значение для добавления ПОСЛЕ него: "; 
    cin >> val;
    head1 = addAfter1(head1, target, val);
    cout << "Список: "; 
    printList1(head1);

    // Удаление K элементов с индекса
    cout << "\nУдаление K элементов с индекса" << endl;
    cout << "Введите ИНДЕКС, с которого удалять: "; 
    cin >> idx;
    cout << "Введите КОЛИЧЕСТВО элементов для удаления: "; 
    cin >> k;
    head1 = deleteK1(head1, idx, k);
    cout << "Список после удаления: "; 
    printList1(head1);

    // Добавление K элементов с индекса
    cout << "\nДобавление K элементов с индекса" << endl;
    cout << "Введите ИНДЕКС, с которого добавлять: "; 
    cin >> idx;
    cout << "Введите КОЛИЧЕСТВО элементов для добавления: "; 
    cin >> k;
    head1 = addK1(head1, idx, k);
    cout << "Список после добавления: "; 
    printList1(head1);

    // Сортировка
    cout << "\nСортировка по возрастанию" << endl;
    head1 = sortList1(head1);
    cout << "Отсортированный список: "; 
    printList1(head1);

    // Удаление списка
    cout << "\nУдаление списка" << endl;
    deleteList1(head1);
    printList1(head1);


    // Двунаправленный список

    cout << "\nРАБОТА С ДВУНАПРАВЛЕННЫМ СПИСКОМ" << endl;

    Node2* head2 = nullptr;

    // Создание
    cout << "\nСоздание списка" << endl;
    cout << "Введите 3 элемента для начального заполнения списка:" << endl;
    for (int i = 0; i < 3; i++) 
    {
        cout << "Элемент " << i + 1 << ": "; 
        cin >> val;
        head2 = addToEnd2(head2, val);
    }
    cout << "Текущий список:" << endl; 
    printList2(head2);

    // Добавление (начало, конец, индекс)
    cout << "\nДобавление (начало, конец, индекс)" << endl;
    cout << "Введите значение для добавления в НАЧАЛО: "; 
    cin >> val;
    head2 = addToStart2(head2, val);
    cout << "Список:" << endl; 
    printList2(head2);

    cout << "Введите значение для добавления в КОНЕЦ: "; 
    cin >> val;
    head2 = addToEnd2(head2, val);
    cout << "Список:" << endl; 
    printList2(head2);

    cout << "Введите значение и ИНДЕКС для добавления: "; 
    cin >> val >> idx;
    head2 = addAtIndex2(head2, val, idx);
    cout << "Список:" << endl; 
    printList2(head2);

    // Добавление до и после заданного
    cout << "\nДобавление до/после заданного" << endl;
    cout << "Введите ЗАДАННЫЙ элемент: "; 
    cin >> target;
    cout << "Введите значение для добавления ДО него: "; 
    cin >> val;
    head2 = addBefore2(head2, target, val);
    cout << "Список:" << endl; 
    printList2(head2);

    cout << "Введите значение для добавления ПОСЛЕ него: "; 
    cin >> val;
    head2 = addAfter2(head2, target, val);
    cout << "Список:" << endl; 
    printList2(head2);

    // Удаление K элементов с индекса
    cout << "\nУдаление K элементов с индекса" << endl;
    cout << "Введите ИНДЕКС, с которого удалять: "; 
    cin >> idx;
    cout << "Введите КОЛИЧЕСТВО элементов для удаления: "; 
    cin >> k;
    head2 = deleteK2(head2, idx, k);
    cout << "Список после удаления:" << endl; 
    printList2(head2);

    // Добавление K элементов с индекса
    cout << "\nДобавление K элементов с индекса" << endl;
    cout << "Введите ИНДЕКС, с которого добавлять: "; 
    cin >> idx;
    cout << "Введите КОЛИЧЕСТВО элементов для добавления: "; 
    cin >> k;
    head2 = addK2(head2, idx, k);
    cout << "Список после добавления:" << endl; 
    printList2(head2);

    // Сортировка
    cout << "\nСортировка по возрастанию" << endl;
    head2 = sortList2(head2);
    cout << "Отсортированный список:" << endl; 
    printList2(head2);

    // Удаление списка
    cout << "\nУдаление списка" << endl;
    deleteList2(head2);
    printList2(head2);

    cout << "\nПрограмма успешно завершена." << endl;
    return 0;
}
