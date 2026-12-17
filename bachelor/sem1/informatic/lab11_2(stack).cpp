#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>
#include <cstring>

using namespace std;

// Структуры узла и стека
struct Node 
{
    char* data;         // Строковые данные
    Node* next_ptr;     // Указатель на следующий узел
};

struct Stack 
{
    Node* head;         // Голова стека (вершина)
    int size;           // Количество элементов
};

// Функции для работы со стеком

// Создание узла и инициализация его полей
void SetNode(Node*& temp, const char* data, Node* next_ptr) 
{
    temp = new Node;
    temp->data = new char[strlen(data) + 1];
    strcpy(temp->data, data);
    temp->next_ptr = next_ptr;
}

// Инициализация стека
void SetStack(Stack& MyStack) 
{
    MyStack.head = nullptr;
    MyStack.size = 0;
}

// Добавление элемента на вершину
void Push(Stack& MyStack, const char* data) 
{
    Node* new_node;
    SetNode(new_node, data, MyStack.head);
    MyStack.head = new_node;
    MyStack.size++;
}

// Удаление элемента с вершины
void Pop(Stack& MyStack) 
{
    if (MyStack.head != nullptr) 
    {
        Node* delete_element = MyStack.head;
        MyStack.head = MyStack.head->next_ptr;
        delete[] delete_element->data;
        delete delete_element;
        MyStack.size--;
    }
}

// Очистка стека
void ClearStack(Stack& MyStack) 
{
    while (MyStack.head != nullptr) 
    {
        Pop(MyStack);
    }
}

// Вывод стека на экран
void Show(Stack& MyStack) 
{
    if (MyStack.head == nullptr) 
    {
        cout << "Стек пуст." << endl;
        return;
    }
    Node* temp = MyStack.head;
    cout << "Стек (вершина слева): ";
    while (temp != nullptr) 
    {
        cout << temp->data << " ";
        temp = temp->next_ptr;
    }
    cout << endl;
}

// Значение головы стека
const char* Peek(Stack& MyStack) 
{
    if (MyStack.head != nullptr) 
    {
        return MyStack.head->data;
    }
    return "";
}

// Добавление в конец (на дно стека)
void addToBottomStack(Stack& MyStack, const char* value) 
{
    Stack temp;
    SetStack(temp);
    while (MyStack.head != nullptr) 
    {
        Push(temp, Peek(MyStack));
        Pop(MyStack);
    }
    Push(MyStack, value);
    while (temp.head != nullptr) 
    {
        Push(MyStack, Peek(temp));
        Pop(temp);
    }
}

// Добавление по индексу (0 - вершина)
void addAtIndexStack(Stack& MyStack, const char* value, int index) 
{
    if (index < 0 || index > MyStack.size) 
    {
        return;
    }
    Stack temp;
    SetStack(temp);
    int currentIndex = 0;
    
    while (MyStack.head != nullptr && currentIndex < index) 
    {
        Push(temp, Peek(MyStack));
        Pop(MyStack);
        currentIndex++;
    }
    Push(MyStack, value);
    while (temp.head != nullptr) 
    {
        Push(MyStack, Peek(temp));
        Pop(temp);
    }
}

// Добавление до заданного элемента
void addBeforeStack(Stack& MyStack, const char* target, const char* value) 
{
    Stack temp;
    SetStack(temp);
    bool found = false;
    char buffer[256];
    
    while (MyStack.head != nullptr) 
    {
        strcpy(buffer, Peek(MyStack));
        Pop(MyStack);
        if (strcmp(buffer, target) == 0 && !found) 
        {
            Push(temp, value);
            found = true;
        }
        Push(temp, buffer);
    }
    while (temp.head != nullptr) 
    {
        Push(MyStack, Peek(temp));
        Pop(temp);
    }
}

// Добавление после заданного элемента
void addAfterStack(Stack& MyStack, const char* target, const char* value) 
{
    Stack temp;
    SetStack(temp);
    bool found = false;
    char buffer[256];
    
    while (MyStack.head != nullptr) 
    {
        strcpy(buffer, Peek(MyStack));
        Pop(MyStack);
        Push(temp, buffer);
        if (strcmp(buffer, target) == 0 && !found) 
        {
            Push(temp, value);
            found = true;
        }
    }
    while (temp.head != nullptr) 
    {
        Push(MyStack, Peek(temp));
        Pop(temp);
    }
}
// Удаление элементов перед и после элемента с заданным ключом
void deleteBeforeAndAfterStack(Stack& MyStack, const char* target) 
{
    if (MyStack.head == nullptr) 
    {
        return;
    }

    Stack temp;
    SetStack(temp);
    char buffer[256];
    bool found = false;

    while (MyStack.head != nullptr) 
    {
        strcpy(buffer, Peek(MyStack));
        Pop(MyStack);

        if (strcmp(buffer, target) == 0 && !found) 
        {
            found = true;
            // Удаляем элемент перед найденным (он сейчас на вершине temp)
            if (temp.head != nullptr) 
            {
                Pop(temp);
            }
            Push(temp, buffer);
            // Удаляем элемент после найденного (он сейчас на вершине MyStack)
            if (MyStack.head != nullptr) 
            {
                Pop(MyStack);
            }
        } 
        else 
        {
            Push(temp, buffer);
        }
    }

    if (!found) 
    {
        cout << "Элемент с ключом \"" << target << "\" не найден." << endl;
    }

    while (temp.head != nullptr) 
    {
        Push(MyStack, Peek(temp));
        Pop(temp);
    }
}

// Добавление K элементов в начало (на вершину стека)
void addKToStartStack(Stack& MyStack, int k) 
{
    char buffer[256];
    for (int i = 0; i < k; i++) 
    {
        cout << "Введите строку для " << i + 1 << "-го элемента в начало: ";
        cin >> buffer;
        Push(MyStack, buffer);
    }
}

// Добавление K элементов в конец (на дно стека)
void addKToEndStack(Stack& MyStack, int k) 
{
    char buffer[256];
    for (int i = 0; i < k; i++) 
    {
        cout << "Введите строку для " << i + 1 << "-го элемента в конец: ";
        cin >> buffer;
        addToBottomStack(MyStack, buffer);
    }
}

// Удаление K элементов начиная с заданного индекса (0 - вершина)
void deleteKStack(Stack& MyStack, int index, int k) 
{
    if (index < 0 || k <= 0) 
    {
        return;
    }
    Stack temp;
    SetStack(temp);
    int currentIndex = 0;
    char buffer[256];
    
    while (MyStack.head != nullptr) 
    {
        strcpy(buffer, Peek(MyStack));
        Pop(MyStack);
        if (currentIndex >= index && currentIndex < index + k) 
        {
            // Пропускаем (элемент удалён)
        } 
        else 
        {
            Push(temp, buffer);
        }
        currentIndex++;
    }
    while (temp.head != nullptr) 
    {
        Push(MyStack, Peek(temp));
        Pop(temp);
    }
}

// Добавление K элементов начиная с заданного индекса (0 - вершина)
void addKStack(Stack& MyStack, int index, int k) 
{
    char buffer[256];
    for (int i = 0; i < k; i++) 
    {
        cout << "Введите строку для " << i + 1 << "-го нового элемента: ";
        cin >> buffer;
        addAtIndexStack(MyStack, buffer, index + i);
    }
}

// Сортировка стека методом вставки по алфавиту (пошаговая)
void sortStack(Stack& MyStack) 
{
    if (MyStack.head == nullptr || MyStack.head->next_ptr == nullptr) 
    {
        return;
    }

    Stack temp;
    SetStack(temp);
    int step = 1;
    char current[256];
    
    while (MyStack.head != nullptr) 
    {
        strcpy(current, Peek(MyStack));
        Pop(MyStack);
        
        while (temp.head != nullptr && strcmp(Peek(temp), current) > 0) 
        {
            Push(MyStack, Peek(temp));
            Pop(temp);
        }
        Push(temp, current);

        cout << "Шаг " << step++ << " (обработан элемент \"" << current << "\"):" << endl;
        cout << "  Вспомогательный стек (отсортированная часть): ";
        Show(temp);
        cout << "  Основной стек (оставшаяся часть):            ";
        Show(MyStack);
    }

    while (temp.head != nullptr) 
    {
        Push(MyStack, Peek(temp));
        Pop(temp);
    }
}

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char val[256], target[256];
    int n, idx, k;

    Stack s;
    SetStack(s);

    // Создание стека
    cout << "Создание стека" << endl;
    cout << "Введите количество элементов для начального заполнения: ";
    cin >> n;
    for (int i = 0; i < n; i++) 
    {
        cout << "Элемент " << i + 1 << ": "; 
        cin >> val;
        Push(s, val);
    }
    Show(s);

    // Удаление элементов перед и после заданного ключа
    cout << "\nУдаление элементов перед и после заданного ключа" << endl;
    cout << "Введите заданный ключ (строку): "; 
    cin >> target;
    deleteBeforeAndAfterStack(s, target);
    Show(s);

    // Добавление по K элементов в начало и в конец стека
    cout << "\nДобавление по K элементов в начало и в конец" << endl;
    cout << "Введите количество элементов K: "; 
    cin >> k;
    addKToStartStack(s, k);
    cout << "После добавления в начало: ";
    Show(s);

    addKToEndStack(s, k);
    cout << "После добавления в конец: ";
    Show(s);

    // Добавление элементов в начало, конец и по индексу (с 0)
    cout << "\nДобавление элементов (начало, конец, индекс с 0)" << endl;
    cout << "Введите строку для добавления в НАЧАЛО (вершину): "; 
    cin >> val;
    Push(s, val);
    Show(s);

    cout << "Введите строку для добавления в КОНЕЦ (дно): "; 
    cin >> val;
    addToBottomStack(s, val);
    Show(s);

    cout << "Введите строку и ИНДЕКС (с 0) для добавления: "; 
    cin >> val >> idx;
    addAtIndexStack(s, val, idx);
    Show(s);

    // Добавление до и после заданного элемента
    cout << "\nДобавление до и после заданного" << endl;
    cout << "Введите ЗАДАННЫЙ элемент: "; 
    cin >> target;
    cout << "Введите строку ДО него: "; 
    cin >> val;
    addBeforeStack(s, target, val);
    Show(s);

    cout << "Введите строку ПОСЛЕ него: "; 
    cin >> val;
    addAfterStack(s, target, val);
    Show(s);

    // Удаление и добавление K элементов по индексу (с 0)
    cout << "\nУдаление K элементов с индекса (с 0)" << endl;
    cout << "Введите ИНДЕКС (с 0) и КОЛИЧЕСТВО: "; 
    cin >> idx >> k;
    deleteKStack(s, idx, k);
    Show(s);

    cout << "\nДобавление K элементов с индекса (с 0)" << endl;
    cout << "Введите ИНДЕКС (с 0) и КОЛИЧЕСТВО: "; 
    cin >> idx >> k;
    addKStack(s, idx, k);
    Show(s);

    // Сортировка по алфавиту
    cout << "\nСортировка стека по алфавиту" << endl;
    sortStack(s);
    cout << "Отсортированный стек: ";
    Show(s);

    // Очистка
    ClearStack(s);
    cout << "\nСтек после очистки: "; 
    Show(s);

    cout << "\nПрограмма завершена успешно" << endl;
    return 0;
}
