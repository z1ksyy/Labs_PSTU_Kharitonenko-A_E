#include <iostream>
#include <clocale>

using namespace std;

int main() 
{
    setlocale(LC_ALL, "Russian");
    char c;
    cout << "Введите символ: ";
    cin >> c;

    // Если символ между 0 и 9, это цифра (используем сравнение ASCII кодов)
    if (c >= '0' && c <= '9') 
    {
        cout << "Это цифра" << endl;
    }
    // Если от A до Z или от a до z, буква
    else if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) 
    {
        cout << "Это буква" << endl;
    }
    // Если что то другое — спецсимвол
    else 
    {
        cout << "Это спецсимвол" << endl;
    }
    
    return 0;
}
