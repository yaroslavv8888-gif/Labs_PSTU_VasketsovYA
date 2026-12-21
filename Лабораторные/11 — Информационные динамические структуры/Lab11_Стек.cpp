#include <iostream>
#include <fstream>

using namespace std;

struct Node
{
    int key;
    Node* next;
};

void push(Node*& top, int val)
{
    Node* p = new Node{};
    p->key = val;
    p->next = top;
    top = p;
}

bool pop(Node*& top, int& val)
{
    if (top == nullptr)
    {
        return false;
    }

    Node* temp = top;
    val = temp->key;
    top = top->next;
    delete temp;
    return true;
}

Node* makeStack(int n)
{
    Node* top = nullptr;
    int x = 0;

    for (int i = 1; i <= n; i++)
    {
        cout << "Введите элемент " << i << ": ";
        cin >> x;
        push(top, x);
    }

    return top;
}

void printStack(Node* top)
{
    if (top == nullptr)
    {
        cout << "Стек пустой" << endl;
        return;
    }

    Node* p = top;
    while (p != nullptr)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void deleteByNum(Node*& top, int pos)
{
    Node* temp = nullptr;
    int x = 0;

    for (int i = 1; i < pos; i++)
    {
        pop(top, x);
        push(temp, x);
    }

    pop(top, x);

    while (pop(temp, x))
    {
        push(top, x);
    }
}

void addKElements(Node*& top, int pos, int k)
{
    Node* temp = nullptr;
    int x = 0;

    for (int i = 1; i < pos; i++)
    {
        pop(top, x);
        push(temp, x);
    }

    Node* newItems = nullptr;
    for (int i = 1; i <= k; i++)
    {
        cout << "Введите новый элемент " << i << ": ";
        cin >> x;
        push(newItems, x);
    }

    while (pop(newItems, x))
    {
        push(top, x);
    }

    while (pop(temp, x))
    {
        push(top, x);
    }
}

void saveToFile(Node* top, const char* fileName)
{
    ofstream f(fileName);
    Node* p = top;
    while (p != nullptr)
    {
        f << p->key << " ";
        p = p->next;
    }
    f.close();
}

void deleteStack(Node*& top)
{
    int x = 0;
    while (pop(top, x))
    {
    }
}

Node* loadFromFile(const char* fileName)
{
    ifstream f(fileName);
    Node* temp = nullptr;
    int x = 0;

    while (f >> x)
    {
        push(temp, x);
    }
    f.close();

    Node* top = nullptr;
    while (pop(temp, x))
    {
        push(top, x);
    }

    return top;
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

    Node* temp = nullptr;
    int x = 0;
    for (int i = 1; i < pos; ++i)
    {
        pop(first, x);
        push(temp, x);
    }
    push(first, value);
    while (pop(temp, x))
        push(first, x);
    return true;
}

bool deleteKElements(Node*& first, int pos, int k)
{
    int n = sizeOf(first);
    if (pos < 1 || pos > n || k < 1 || k > n - pos + 1)
        return false;

    for (int i = 0; i < k; ++i)
        deleteByNum(first, pos);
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

    Node* first = makeStack(n);
    if (!cin)
    {
        deleteStack(first);
        return 1;
    }
    cout << "Исходная структура: ";
    printStack(first);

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
                addKElements(first, pos, k);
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
            saveToFile(first, "stack.txt");
            deleteStack(first);
            cout << "После очистки: ";
            printStack(first);
            first = loadFromFile("stack.txt");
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
        printStack(first);
    }

    deleteStack(first);
    cout << "После удаления: ";
    printStack(first);
    return 0;
}
