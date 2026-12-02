#include <iostream>
#include <clocale>

using namespace std;

struct Advertising 
{
    int adsShown;           // сколько объявлений показано
    double Percentage; // сколько процентов нажали
    double avgPerClick;// средний доход за клик
};

int main() 
{
    setlocale(LC_ALL, "Russian");
    Advertising ad;
    
    cout << "Введите количество показанных объявлений: ";
    cin >> ad.adsShown;
    cout << "Введите процент нажатий: ";
    cin >> ad.Percentage;
    cout << "Введите средний доход за одно нажатие: ";
    cin >> ad.avgPerClick;

    // Расчет: перемножаем все 3 поля
    double total = ad.adsShown * ad.Percentage * ad.avgPerClick;
    
    cout << "Доход от показа рекламы: " << total << endl;
    return 0;
}
