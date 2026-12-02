#include <iostream>
#include <windows.h>
#include <string>

using namespace std;


// Структуры узла и стека
struct Node 
{
    int data;           // Данные
    Node* next_ptr;     // Указатель на следующий узел
};

struct Stack 
{
    Node* head;         // Голова стека
    int size;           // Количество элементов
};


// Функции для работы со стеком


// Создание узла и инициализация его полей
void SetNode(Node*& temp, int data, Node* next_ptr) 
{
    temp = new Node;
    temp->next_ptr = next_ptr;
    temp->data = data;
}

// Инициализация стека
void SetStack(Stack& MyStack) 
{
    MyStack.head = nullptr;
    MyStack.size = 0;
}

// Добавление элемента на вершину
void Push(Stack& MyStack, const int& data) 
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
        delete delete_element;
        MyStack.size--;
    }
}

// Очистка стека
void ClearStack(Stack& MyStack) 
{
    while (MyStack.head != nullptr) 
    {
        Node* delete_element = MyStack.head;
        MyStack.head = MyStack.head->next_ptr;
        delete delete_element;
        MyStack.size--;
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

// Операции со стеком

// Значение головы стека
int Peek(Stack& MyStack) 
{
    if (MyStack.head != nullptr) 
    {
        return MyStack.head->data;
    }
    return -1;
}

// Вспомогательная функция для создания копии стека
void copyStack(Stack& source, Stack& dest) 
{
    Stack temp;
    SetStack(temp);
    while (source.head != nullptr) 
    {
        Push(temp, Peek(source));
        Pop(source);
    }
    while (temp.head != nullptr) 
    {
        Push(source, Peek(temp));
        Push(dest, Peek(temp));
        Pop(temp);
    }
}

// Добавление в конец (на дно стека)
void addToBottomStack(Stack& MyStack, int value) 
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
void addAtIndexStack(Stack& MyStack, int value, int index) 
{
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
void addBeforeStack(Stack& MyStack, int target, int value) 
{
    Stack temp;
    SetStack(temp);
    bool found = false;
    
    while (MyStack.head != nullptr) 
    {
        int current = Peek(MyStack);
        Pop(MyStack);
        if (current == target && !found) 
        {
            Push(temp, value);
            found = true;
        }
        Push(temp, current);
    }
    while (temp.head != nullptr) 
    {
        Push(MyStack, Peek(temp));
        Pop(temp);
    }
}

// Добавление после заданного элемента
void addAfterStack(Stack& MyStack, int target, int value) 
{
    Stack temp;
    SetStack(temp);
    bool found = false;
    
    while (MyStack.head != nullptr) 
    {
        int current = Peek(MyStack);
        Pop(MyStack);
        Push(temp, current);
        if (current == target && !found) 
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

// Удаление K элементов с заданного индекса
void deleteKStack(Stack& MyStack, int index, int k) 
{
    Stack temp;
    SetStack(temp);
    int currentIndex = 0;
    
    while (MyStack.head != nullptr) 
    {
        int val = Peek(MyStack);
        Pop(MyStack);
        if (currentIndex >= index && currentIndex < index + k) 
        {
            // Пропускаем (удаляем)
        } 
        else 
        {
            Push(temp, val);
        }
        currentIndex++;
    }
    while (temp.head != nullptr) 
    {
        Push(MyStack, Peek(temp));
        Pop(temp);
    }
}

// Добавление K элементов с заданного индекса
void addKStack(Stack& MyStack, int index, int k) 
{
    for (int i = 0; i < k; i++) 
    {
        int val;
        cout << "Введите значение для " << i + 1 << "-го элемента: ";
        cin >> val;
        addAtIndexStack(MyStack, val, index);
    }
}

// Сортировка стека
void sortStack(Stack& MyStack, bool ascending) 
{
    Stack temp;
    SetStack(temp);
    
    while (MyStack.head != nullptr) 
    {
        int current = Peek(MyStack);
        Pop(MyStack);
        
        while (temp.head != nullptr && (ascending ? Peek(temp) < current : Peek(temp) > current)) 
        {
            Push(MyStack, Peek(temp));
            Pop(temp);
        }
        Push(temp, current);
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

    int val, idx, k, target;

    Stack s;
    SetStack(s);

    // Создание
    cout << "Создание стека" << endl;
    cout << "Введите 3 элемента:" << endl;
    for (int i = 0; i < 3; i++) 
    {
        cout << "Элемент " << i + 1 << ": "; 
        cin >> val;
        Push(s, val);
    }
    Show(s);

    // Добавление элементов в начало и конец стека
    cout << "\nДобавление элементов" << endl;
    cout << "Введите значение для добавления в НАЧАЛО (вершину): "; 
    cin >> val;
    Push(s, val);
    Show(s);

    cout << "Введите значение для добавления в КОНЕЦ (дно): "; 
    cin >> val;
    addToBottomStack(s, val);
    Show(s);

    cout << "Введите значение и ИНДЕКС для добавления: "; 
    cin >> val >> idx;
    addAtIndexStack(s, val, idx);
    Show(s);

    // Добавление до/после
    cout << "\nДобавление до/после заданного" << endl;
    cout << "Введите ЗАДАННЫЙ элемент: "; 
    cin >> target;
    cout << "Введите значение ДО него: "; 
    cin >> val;
    addBeforeStack(s, target, val);
    Show(s);

    cout << "Введите значение ПОСЛЕ него: "; 
    cin >> val;
    addAfterStack(s, target, val);
    Show(s);

    // Удаление K элемнтов
    cout << "\nУдаление K элементов с индекса" << endl;
    cout << "Введите ИНДЕКС и КОЛИЧЕСТВО: "; 
    cin >> idx >> k;
    deleteKStack(s, idx, k);
    Show(s);

    // Добавление K элементов
    cout << "\nДобавление K элементов с индекса" << endl;
    cout << "Введите ИНДЕКС и КОЛИЧЕСТВО: "; 
    cin >> idx >> k;
    addKStack(s, idx, k);
    Show(s);

    // Сортировка
    cout << "\nСортировка стека" << endl;
    cout << "1 - по возрастанию, 0 - по убыванию: "; 
    cin >> val;
    sortStack(s, val == 1);
    Show(s);

    // Удаление
    ClearStack(s);
    cout << "Стек после очистки: "; 
    Show(s);

    cout << "\nПрограмма завершена успешно" << endl;
    return 0;
}
