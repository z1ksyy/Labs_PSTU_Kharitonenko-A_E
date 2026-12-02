#include <iostream>
#include <windows.h>

using namespace std;

struct Node 
{
    char data;          // Данные (скобки)
    Node* next_ptr;     // Указатель на следующий узел
};

struct Stack 
{
    Node* head;         // Голова стека
    int size;           // Количество элементов
};

// Функции стека
void SetNode(Node*& temp, char data, Node* next_ptr) 
{
    temp = new Node;
    temp->next_ptr = next_ptr;
    temp->data = data;
}

void SetStack(Stack& MyStack) 
{
    MyStack.head = nullptr;
    MyStack.size = 0;
}

void Push(Stack& MyStack, const char& data) 
{
    Node* new_node;
    SetNode(new_node, data, MyStack.head);
    MyStack.head = new_node;
    MyStack.size++;
}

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

int main() 
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // Создается объект стека
    Stack MyStack;
    SetStack(MyStack); // Указатель head устанавливается в NULL
    
    char data;
    int n;
    bool f = false;
    
    cout << "Сколько символов хотите ввести? ";
    cin >> n;
    cout << "Введите символы: " << endl;
    
    for (int i = 1; i <= n; i++) 
    {
        cin >> data;
        
        // Если символ — открывающая скобка, то он добавляется в стек
        if (data == '(' || data == '[' || data == '{') 
        {
            Push(MyStack, data);
            f = true;
        }
        // Проверка на закрывающие скобки
        else if (data == ')' || data == ']' || data == '}') 
        {
            if (MyStack.head != nullptr) 
            {
                // Проверяет, соответствует ли текущая закрывающая скобка
                // открывающей скобке на вершине стека
                if ((data == ')' && MyStack.head->data == '(') || 
                    (data == ']' && MyStack.head->data == '[') || 
                    (data == '}' && MyStack.head->data == '{')) 
                {
                    Pop(MyStack); // Удаляет открывающую скобку из стека
                }
                else 
                {
                    cout << "Ошибка" << endl;
                    ClearStack(MyStack);
                    return 0;
                }
            }
            else 
            {
                cout << "Ошибка" << endl;
                ClearStack(MyStack);
                return 0;
            }
        }
    }
    
    // Проверка после цикла
    if (MyStack.head == nullptr && f == true) 
    {
        cout << "Все скобки расположены верно" << endl;
    } 
    else 
    {
        cout << "Ошибка" << endl;
    }
    
    // Очищается стек, освобождается память
    ClearStack(MyStack);
    
    return 0;
}
