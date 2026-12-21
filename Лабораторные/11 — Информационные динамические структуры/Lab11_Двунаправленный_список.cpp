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
        Node* p = new Node{};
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
        Node* item = new Node{};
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
    int x = 0;

    while (f >> x)
    {
        Node* p = new Node{};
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

int sizeOf(const Node* first)
{
    int n = 0;
    for (const Node* p = first; p != nullptr; p = p->next)
        ++n;
    return n;
}

int findPosition(const Node* first, int value)
{
    int pos = 1;
    for (const Node* p = first; p != nullptr; p = p->next, ++pos)
    {
        if (p->key == value)
            return pos;
    }
    return 0;
}

bool insertOne(Node*& first, int pos, int value)
{
    int n = sizeOf(first);
    if (pos < 1 || pos - 1 > n)
        return false;

    Node* prev = nullptr;
    Node* next = first;
    for (int i = 1; i < pos; ++i)
    {
        prev = next;
        next = next->next;
    }

    Node* p = new Node{};
    p->key = value;
    p->next = next;
    p->prev = prev;
    if (next != nullptr)
        next->prev = p;
    if (prev == nullptr)
        first = p;
    else
        prev->next = p;
    return true;
}

bool deleteKElements(Node*& first, int pos, int k)
{
    int n = sizeOf(first);
    if (pos < 1 || pos > n || k < 1 || k > n - pos + 1)
        return false;

    for (int i = 0; i < k; ++i)
        first = deleteByNum(first, pos);
    return true;
}

void sortByInsertion(Node* first)
{
    if (first == nullptr)
        return;

    for (Node* current = first->next; current != nullptr; current = current->next)
    {
        int value = current->key;
        Node* p = first;
        while (p != current && p->key <= value)
            p = p->next;

        // Сдвигаем ключи отсортированной части вправо.
        while (p != current)
        {
            int nextValue = p->key;
            p->key = value;
            value = nextValue;
            p = p->next;
        }
        current->key = value;
    }
}

int main()
{
    int n;
    cout << "Введите количество элементов: ";
    if (!(cin >> n) || n < 0)
        return 1;

    Node* first = makeList(n);
    if (!cin)
    {
        deleteList(first);
        return 1;
    }
    cout << "Исходная структура: ";
    printList(first);

    int command;
    int value, pos, k;
    while (true)
    {
        cout << "\n1 — в начало, 2 — в конец, 3 — по позиции\n"
             << "4 — перед значением, 5 — после значения\n"
             << "6 — добавить K, 7 — удалить K, 8 — сортировать вставками\n"
             << "9 — сохранить, очистить и восстановить, 0 — удалить и выйти\n";
        if (!(cin >> command) || command == 0)
            break;

        bool ok = true;
        switch (command)
        {
        case 1:
        case 2:
        case 3:
            pos = command == 1 ? 1 : sizeOf(first) + 1;
            if (command == 3)
            {
                cout << "Введите позицию: ";
                cin >> pos;
            }
            cout << "Введите новый элемент: ";
            if (!(cin >> value))
                break;
            ok = insertOne(first, pos, value);
            break;
        case 4:
        case 5:
            cout << "Введите значение для поиска и новый элемент: ";
            if (!(cin >> pos >> value))
                break;
            pos = findPosition(first, pos);
            ok = pos != 0 && insertOne(first, pos + (command == 5), value);
            break;
        case 6:
            cout << "Введите позицию и количество элементов: ";
            if (!(cin >> pos >> k))
                break;
            ok = pos >= 1 && pos - 1 <= sizeOf(first) && k > 0;
            if (ok)
                first = addKElements(first, pos, k);
            break;
        case 7:
            cout << "Введите позицию и количество элементов: ";
            if (!(cin >> pos >> k))
                break;
            ok = deleteKElements(first, pos, k);
            break;
        case 8:
            sortByInsertion(first);
            break;
        case 9:
            saveToFile(first, "doubly_list.txt");
            first = deleteList(first);
            cout << "После очистки: ";
            printList(first);
            first = loadFromFile("doubly_list.txt");
            break;
        default:
            ok = false;
            break;
        }

        if (!cin)
            break;
        if (!ok)
            cout << "Операцию выполнить нельзя" << endl;
        cout << "Результат: ";
        printList(first);
    }

    first = deleteList(first);
    cout << "После удаления: ";
    printList(first);
    return 0;
}
