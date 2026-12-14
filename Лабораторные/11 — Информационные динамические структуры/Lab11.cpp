#include <iostream>
#include <fstream>

using namespace std;

struct Node
{
    int key;
    Node* next;
};

// 1. Создание списка
Node* makeList(int n)
{
    Node* first = nullptr;
    Node* last = nullptr;

    for (int i = 1; i <= n; i++)
    {
        Node* p = new Node;
        cout << "Введите элемент " << i << ": ";
        cin >> p->key;
        p->next = nullptr;

        if (first == nullptr)
        {
            first = p;
            last = p;
        }
        else
        {
            last->next = p;
            last = p;
        }
    }

    return first;
}

// 2. Печать списка
void printList(Node* first)
{
    if (first == nullptr)
    {
        cout << "Список пустой" << endl;
        return;
    }

    Node* p = first;
    while (p != nullptr)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

// 3. Удаление элемента с заданным номером (нумерация с 1)
Node* deleteByNum(Node* first, int pos)
{
    if (first == nullptr || pos < 1)
    {
        cout << "Невозможно удалить элемент" << endl;
        return first;
    }

    if (pos == 1)
    {
        Node* temp = first;
        first = first->next;
        delete temp;
        return first;
    }

    Node* p = first;
    for (int i = 1; i < pos - 1 && p->next != nullptr; i++)
    {
        p = p->next;
    }

    if (p->next == nullptr)
    {
        cout << "Элемента с таким номером нет" << endl;
        return first;
    }

    Node* temp = p->next;
    p->next = temp->next;
    delete temp;

    return first;
}

// 4. Добавление K элементов, начиная с заданного номера (нумерация с 1)
Node* addKElements(Node* first, int pos, int k)
{
    if (pos < 1 || k <= 0)
    {
        cout << "Некорректные параметры добавления" << endl;
        return first;
    }

    Node* prev = nullptr;
    if (pos > 1)
    {
        prev = first;
        for (int i = 1; i < pos - 1 && prev != nullptr; i++)
        {
            prev = prev->next;
        }

        if (prev == nullptr)
        {
            cout << "Некорректный номер позиции" << endl;
            return first;
        }
    }

    Node* newFirst = nullptr;
    Node* newLast = nullptr;

    for (int i = 1; i <= k; i++)
    {
        Node* p = new Node;
        cout << "Введите новый элемент " << i << ": ";
        cin >> p->key;
        p->next = nullptr;

        if (newFirst == nullptr)
        {
            newFirst = p;
            newLast = p;
        }
        else
        {
            newLast->next = p;
            newLast = p;
        }
    }

    if (pos == 1)
    {
        newLast->next = first;
        first = newFirst;
    }
    else
    {
        newLast->next = prev->next;
        prev->next = newFirst;
    }

    return first;
}

// 5. Запись списка в файл
void saveToFile(Node* first, const char* fileName)
{
    ofstream f(fileName);
    if (!f)
    {
        cout << "Ошибка открытия файла для записи" << endl;
        return;
    }

    Node* p = first;
    while (p != nullptr)
    {
        f << p->key << " ";
        p = p->next;
    }

    f.close();
}

// 6. Уничтожение списка
Node* deleteList(Node* first)
{
    while (first != nullptr)
    {
        Node* temp = first;
        first = first->next;
        delete temp;
    }

    return nullptr;
}

// 7. Восстановление списка из файла
Node* loadFromFile(const char* fileName)
{
    ifstream f(fileName);
    if (!f)
    {
        cout << "Ошибка открытия файла для чтения" << endl;
        return nullptr;
    }

    Node* first = nullptr;
    Node* last = nullptr;
    int x;

    while (f >> x)
    {
        Node* p = new Node;
        p->key = x;
        p->next = nullptr;

        if (first == nullptr)
        {
            first = p;
            last = p;
        }
        else
        {
            last->next = p;
            last = p;
        }
    }

    f.close();
    return first;
}

int main()
{
    int n, pos, k;

    cout << "Введите количество элементов списка: ";
    cin >> n;

    Node* list = makeList(n);
    cout << "Исходный список: ";
    printList(list);

    cout << "Введите номер элемента для удаления: ";
    cin >> pos;
    list = deleteByNum(list, pos);
    cout << "Список после удаления: ";
    printList(list);

    cout << "Введите номер позиции для добавления: ";
    cin >> pos;
    cout << "Введите количество добавляемых элементов K: ";
    cin >> k;
    list = addKElements(list, pos, k);
    cout << "Список после добавления: ";
    printList(list);

    saveToFile(list, "list.txt");
    list = deleteList(list);
    cout << "После записи в файл и уничтожения: ";
    printList(list);

    list = loadFromFile("list.txt");
    cout << "Восстановленный из файла список: ";
    printList(list);

    list = deleteList(list);

    return 0;
}
