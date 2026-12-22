#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Advertising
{
    int count;
    double clickPercent;
    double avgIncome;
};

struct Employee
{
    string name;
    int days;
    double dailyRate;
    double bonus;
};

void taskAdvertising()
{
    Advertising ad{};
    cout << "Количество объявлений: ";
    if (!(cin >> ad.count))
        return;
    cout << "Процент кликов: ";
    if (!(cin >> ad.clickPercent))
        return;
    cout << "Средний доход за клик: ";
    if (!(cin >> ad.avgIncome))
        return;

    double total = ad.count * ad.clickPercent * ad.avgIncome;
    cout << "Общий доход: " << total << endl;
}

void taskEmployee()
{
    Employee emp{};
    cout << "ФИО работника: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, emp.name);
    cout << "Отработанные дни: ";
    if (!(cin >> emp.days))
        return;
    cout << "Оплата за день: ";
    if (!(cin >> emp.dailyRate))
        return;
    cout << "Премия: ";
    if (!(cin >> emp.bonus))
        return;

    double salary = emp.days * emp.dailyRate + emp.bonus;
    cout << "Сотрудник: " << emp.name << endl;
    cout << "Заработная плата: " << salary << endl;
}

void taskStringReverse()
{
    string word;
    cout << "Введите слово: ";
    if (!(cin >> word) || word.empty())
        return;

    if (word.size() > 5)
        word[0] = 'X';
    else
        word[word.size() - 1] = 'X';

    cout << "Результат: ";
    for (size_t i = word.size(); i > 0; --i)
        cout << word[i - 1];
    cout << endl;
}

void taskRandomArraySum()
{
    int n = 0;
    cout << "Размер массива: ";
    if (!(cin >> n) || n <= 0)
        return;

    int* arr = new int[n];
    int sum = 0;

    cout << "Массив: ";
    for (int i = 0; i < n; ++i)
    {
        *(arr + i) = rand() % 100 + 1;
        cout << *(arr + i) << (i + 1 < n ? " " : "");
        sum += *(arr + i);
    }
    cout << endl;
    cout << "Сумма элементов: " << sum << endl;

    delete[] arr;
}

void taskReplaceEven()
{
    int n = 0;
    cout << "Размер массива: ";
    if (!(cin >> n) || n <= 0)
        return;

    int* arr = new int[n];
    int* copy = new int[n];

    cout << "Введите элементы: ";
    for (int i = 0; i < n; ++i)
    {
        if (!(cin >> *(arr + i)))
        {
            delete[] copy;
            delete[] arr;
            return;
        }
        *(copy + i) = *(arr + i);
    }

    for (int i = 0; i < n; ++i)
    {
        if (*(copy + i) % 2 == 0)
        {
            if (i == 0 || i == n - 1)
                *(arr + i) = 0;
            else
                *(arr + i) = *(copy + i - 1) + *(copy + i + 1);
        }
    }

    cout << "После замены: ";
    for (int i = 0; i < n; ++i)
        cout << *(arr + i) << (i + 1 < n ? " " : "");
    cout << endl;

    delete[] copy;
    delete[] arr;
}

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    int choice = 0;
    while (true)
    {
        cout << "Выберите задачу:" << endl;
        cout << "1 - Структуры: доход от рекламы" << endl;
        cout << "2 - Структуры: зарплата сотрудника" << endl;
        cout << "3 - Строки: замена символа и разворот" << endl;
        cout << "4 - Массивы: случайный массив и сумма" << endl;
        cout << "5 - Массивы: замена чётных на сумму соседей" << endl;
        cout << "0 - Выход" << endl;
        cout << "Ваш выбор: ";

        if (!(cin >> choice) || choice == 0)
            break;

        cout << endl;
        switch (choice)
        {
        case 1:
            taskAdvertising();
            break;
        case 2:
            taskEmployee();
            break;
        case 3:
            taskStringReverse();
            break;
        case 4:
            taskRandomArraySum();
            break;
        case 5:
            taskReplaceEven();
            break;
        default:
            cout << "Некорректный выбор!" << endl;
            break;
        }
        cout << endl;
    }

    return 0;
}
