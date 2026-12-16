#include <iostream>
#include <fstream>

using namespace std;

struct Node
{
    int key;
    Node* prev;
    Node* next;
};

Node* makeList(int n)
{
    Node* first = nullptr;
    Node* last = nullptr;

    for (int i = 1; i <= n; i++)
    {
        Node* p = new Node;
        cout << "Введите элемент " << i << ": ";
        cin >> p->key;
        p->prev = last;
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

Node* deleteByNum(Node* first, int pos)
{
    Node* p = first;
    for (int i = 1; i < pos; i++)
    {
        p = p->next;
    }

    if (p->prev != nullptr)
    {
        p->prev->next = p->next;
    }
    else
    {
        first = p->next;
    }

    if (p->next != nullptr)
    {
        p->next->prev = p->prev;
    }

    delete p;
    return first;
}

Node* addKElements(Node* first, int pos, int k)
{
    Node* newFirst = nullptr;
    Node* newLast = nullptr;

    for (int i = 1; i <= k; i++)
    {
        Node* item = new Node;
        cout << "Введите новый элемент " << i << ": ";
        cin >> item->key;
        item->prev = newLast;
        item->next = nullptr;

        if (newFirst == nullptr)
        {
            newFirst = item;
            newLast = item;
        }
        else
        {
            newLast->next = item;
            newLast = item;
        }
    }

    if (pos == 1)
    {
        newLast->next = first;
        if (first != nullptr)
        {
            first->prev = newLast;
        }
        first = newFirst;
    }
    else
    {
        Node* p = first;
        for (int i = 1; i < pos - 1; i++)
        {
            p = p->next;
        }

        Node* after = p->next;
        p->next = newFirst;
        newFirst->prev = p;
        newLast->next = after;

        if (after != nullptr)
        {
            after->prev = newLast;
        }
    }

    return first;
}

void saveToFile(Node* first, const char* fileName)
{
    ofstream f(fileName);
    Node* p = first;
    while (p != nullptr)
    {
        f << p->key << " ";
        p = p->next;
    }
    f.close();
}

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

Node* loadFromFile(const char* fileName)
{
    ifstream f(fileName);
    Node* first = nullptr;
    Node* last = nullptr;
    int x;

    while (f >> x)
    {
        Node* p = new Node;
        p->key = x;
        p->prev = last;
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

    saveToFile(list, "doubly_list.txt");
    list = deleteList(list);
    cout << "После записи в файл и уничтожения: ";
    printList(list);

    list = loadFromFile("doubly_list.txt");
    cout << "Восстановленный из файла список: ";
    printList(list);

    list = deleteList(list);
    return 0;
}
