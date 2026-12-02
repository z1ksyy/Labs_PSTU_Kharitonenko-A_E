#include <iostream>
#include <string>
#include <clocale>

using namespace std;

struct Employee 
{
    string Name;    // ФИО работника
    int days;     // отработанные дни
    double dailyPay;    // оплата за день
    double bonus;       // премия
};

int main() 
{
    setlocale(LC_ALL, "Russian")
    Employee emp;

    cout << "Введите ФИО работника: ";
    cin.ignore(); // очистка буфера перед getline
    getline(cin, emp.Name);

    cout << "Введите кол-во отработанных дней: ";
    cin >> emp.days;
    cout << "Введите оплату за день: ";
    cin >> emp.dailyPay;
    cout << "Введите премию: ";
    cin >> emp.bonus;

    // Расчет: дни * оплата + премия
    double salary = (emp.days * emp.dailyPay) + emp.bonus;

    cout << "Заработная плата работника " << emp.Name << ": " << salary << endl;
    return 0;
}
