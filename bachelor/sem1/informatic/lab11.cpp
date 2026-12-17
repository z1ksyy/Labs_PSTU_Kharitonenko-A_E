#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>
#include <cstring>

using namespace std;

// Узел однонаправленного списка
struct Node1 
{
    int data;
    Node1* next;
};

// Узел двунаправленного списка (Вариант 21: ключевое поле типа char*)
struct Node2 
{
    char* data;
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
    if (index < 0) 
    {
        return head;
    }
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

// Удаление K элементов начиная с заданного индекса (0 - начало)
Node1* deleteK1(Node1* head, int index, int k) 
{
    if (!head || index < 0 || k <= 0) 
    {
        return head;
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

// Добавление K элементов начиная с заданного индекса (0 - начало)
Node1* addK1(Node1* head, int index, int k) 
{
    for (int i = 0; i < k; ++i) 
    {
        int val;
        cout << "Введите значение для " << i + 1 << "-го нового элемента: ";
        cin >> val;
        head = addAtIndex1(head, val, index + i); 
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
// Функции для двунаправленного списка (Вариант 21)

// Вспомогательная функция создания узла со строкой
Node2* createNode2(const char* value) 
{
    Node2* newNode = new Node2;
    newNode->data = new char[strlen(value) + 1];
    strcpy(newNode->data, value);
    newNode->next = nullptr;
    newNode->prev = nullptr;
    return newNode;
}

// Добавление в начало
Node2* addToStart2(Node2* head, const char* value) 
{
    Node2* newNode = createNode2(value);
    newNode->next = head;
    if (head) 
    {
        head->prev = newNode;
    }
    return newNode;
}

// Добавление в конец
Node2* addToEnd2(Node2* head, const char* value) 
{
    Node2* newNode = createNode2(value);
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
Node2* addAtIndex2(Node2* head, const char* value, int index) 
{
    if (index < 0) 
    {
        return head;
    }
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
    Node2* newNode = createNode2(value);
    newNode->next = temp->next;
    newNode->prev = temp;
    if (temp->next) 
    {
        temp->next->prev = newNode;
    }
    temp->next = newNode;
    return head;
}

// Добавление перед заданным элементом (по значению ключа)
Node2* addBefore2(Node2* head, const char* target, const char* value) 
{
    Node2* temp = head;
    while (temp && strcmp(temp->data, target) != 0) 
    {
        temp = temp->next;
    }
    if (!temp) 
    {
        return head;
    }
    Node2* newNode = createNode2(value);
    newNode->next = temp;
    newNode->prev = temp->prev;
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

// Добавление после заданного элемента (по значению ключа)
Node2* addAfter2(Node2* head, const char* target, const char* value) 
{
    Node2* temp = head;
    while (temp && strcmp(temp->data, target) != 0) 
    {
        temp = temp->next;
    }
    if (temp) 
    {
        Node2* newNode = createNode2(value);
        newNode->next = temp->next;
        newNode->prev = temp;
        if (temp->next) 
        {
            temp->next->prev = newNode;
        }
        temp->next = newNode;
    }
    return head;
}

// Удаление элементов ПЕРЕД и ПОСЛЕ элемента с заданным ключом (Вариант 21)
Node2* deleteBeforeAndAfter2(Node2* head, const char* target) 
{
    Node2* temp = head;
    while (temp && strcmp(temp->data, target) != 0) 
    {
        temp = temp->next;
    }

    if (!temp) 
    {
        cout << "Элемент с ключом \"" << target << "\" не найден." << endl;
        return head;
    }

    // Удаление элемента ПЕРЕД найденным
    if (temp->prev) 
    {
        Node2* toDeletePrev = temp->prev;
        if (toDeletePrev->prev) 
        {
            toDeletePrev->prev->next = temp;
            temp->prev = toDeletePrev->prev;
        } 
        else 
        {
            head = temp;
            temp->prev = nullptr;
        }
        delete[] toDeletePrev->data;
        delete toDeletePrev;
    }

    // Удаление элемента ПОСЛЕ найденного
    if (temp->next) 
    {
        Node2* toDeleteNext = temp->next;
        temp->next = toDeleteNext->next;
        if (toDeleteNext->next) 
        {
            toDeleteNext->next->prev = temp;
        }
        delete[] toDeleteNext->data;
        delete toDeleteNext;
    }

    return head;
}

// Добавление K элементов в НАЧАЛО списка (Вариант 21)
Node2* addKToStart2(Node2* head, int k) 
{
    char buffer[256];
    for (int i = 0; i < k; ++i) 
    {
        cout << "Введите строку для " << i + 1 << "-го элемента в начало: ";
        cin >> buffer;
        head = addToStart2(head, buffer);
    }
    return head;
}

// Добавление K элементов в КОНЕЦ списка (Вариант 21)
Node2* addKToEnd2(Node2* head, int k) 
{
    char buffer[256];
    for (int i = 0; i < k; ++i) 
    {
        cout << "Введите строку для " << i + 1 << "-го элемента в конец: ";
        cin >> buffer;
        head = addToEnd2(head, buffer);
    }
    return head;
}

// Удаление K элементов начиная с заданного индекса (0 - начало)
Node2* deleteK2(Node2* head, int index, int k) 
{
    if (!head || index < 0 || k <= 0) 
    {
        return head;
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
        delete[] toDelete->data;
        delete toDelete;
    }
    return head;
}

// Добавление K элементов начиная с заданного индекса (0 - начало)
Node2* addK2(Node2* head, int index, int k) 
{
    char buffer[256];
    for (int i = 0; i < k; ++i) 
    {
        cout << "Введите строку для " << i + 1 << "-го нового элемента: ";
        cin >> buffer;
        head = addAtIndex2(head, buffer, index + i); 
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

// Сортировка методом вставки по алфавиту (пошаговая)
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
        char* insertedVal = current->data;

        current->prev = nullptr;
        current->next = nullptr;

        if (!sorted || strcmp(current->data, sorted->data) < 0) 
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
            while (temp->next && strcmp(temp->next->data, current->data) < 0) 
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

        cout << "Шаг " << step++ << " (вставлен элемент \"" << insertedVal << "\"):" << endl;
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
        delete[] temp->data;
        delete temp;
    }
}

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int val, idx, k, target, n;

    // 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК
    cout << "РАБОТА С ОДНОНАПРАВЛЕННЫМ СПИСКОМ" << endl;

    Node1* head1 = nullptr;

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

    cout << "\nДобавление (начало, конец, индекс с 0)" << endl;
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

    cout << "Введите значение и ИНДЕКС (с 0) для добавления: "; 
    cin >> val >> idx;
    head1 = addAtIndex1(head1, val, idx);
    cout << "Список: "; 
    printList1(head1);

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

    cout << "\nУдаление K элементов с индекса (с 0)" << endl;
    cout << "Введите ИНДЕКС (с 0), с которого удалять: "; 
    cin >> idx;
    cout << "Введите КОЛИЧЕСТВО элементов для удаления: "; 
    cin >> k;
    head1 = deleteK1(head1, idx, k);
    cout << "Список после удаления: "; 
    printList1(head1);

    cout << "\nДобавление K элементов с индекса (с 0)" << endl;
    cout << "Введите ИНДЕКС (с 0), с которого добавлять: "; 
    cin >> idx;
    cout << "Введите КОЛИЧЕСТВО элементов для добавления: "; 
    cin >> k;
    head1 = addK1(head1, idx, k);
    cout << "Список после добавления: "; 
    printList1(head1);

    cout << "\nСортировка по возрастанию" << endl;
    head1 = sortList1(head1);
    cout << "Отсортированный список: "; 
    printList1(head1);

    cout << "\nУдаление списка" << endl;
    deleteList1(head1);
    printList1(head1);

    // 2. ДВУНАПРАВЛЕННЫЙ СПИСОК (ВАРИАНТ 21: КЛЮЧ char*)
    cout << "\nРАБОТА С ДВУНАПРАВЛЕННЫМ СПИСКОМ (ВАРИАНТ 21)" << endl;

    Node2* head2 = nullptr;
    char strVal[256], strTarget[256];

    cout << "\n1. Формирование списка" << endl;
    cout << "Введите количество элементов для начального заполнения: ";
    cin >> n;
    for (int i = 0; i < n; i++) 
    {
        cout << "Элемент " << i + 1 << ": "; 
        cin >> strVal;
        head2 = addToEnd2(head2, strVal);
    }
    cout << "Сформированный список:" << endl; 
    printList2(head2);

    cout << "\n2. Удаление элементов ПЕРЕД и ПОСЛЕ заданного ключа" << endl;
    cout << "Введите заданный ключ (строку): "; 
    cin >> strTarget;
    head2 = deleteBeforeAndAfter2(head2, strTarget);
    cout << "Список после удаления соседей:" << endl; 
    printList2(head2);

    cout << "\n3. Добавление по K элементов в начало и в конец" << endl;
    cout << "Введите количество элементов K: "; 
    cin >> k;
    head2 = addKToStart2(head2, k);
    cout << "Список после добавления в начало:" << endl; 
    printList2(head2);

    head2 = addKToEnd2(head2, k);
    cout << "Список после добавления в конец:" << endl; 
    printList2(head2);

    cout << "\n4. Добавление и удаление K элементов с индекса (с 0)" << endl;
    cout << "Введите ИНДЕКС (с 0), с которого добавлять: "; 
    cin >> idx;
    cout << "Введите КОЛИЧЕСТВО элементов для добавления: "; 
    cin >> k;
    head2 = addK2(head2, idx, k);
    cout << "Список после добавления по индексу:" << endl; 
    printList2(head2);

    cout << "Введите ИНДЕКС (с 0), с которого удалять: "; 
    cin >> idx;
    cout << "Введите КОЛИЧЕСТВО элементов для удаления: "; 
    cin >> k;
    head2 = deleteK2(head2, idx, k);
    cout << "Список после удаления по индексу:" << endl; 
    printList2(head2);

    cout << "\n5. Пошаговая сортировка по алфавиту" << endl;
    head2 = sortList2(head2);
    cout << "Отсортированный список:" << endl; 
    printList2(head2);

    cout << "\n6. Удаление списка" << endl;
    deleteList2(head2);
    printList2(head2);

    cout << "\nПрограмма успешно завершена." << endl;
    return 0;
}
