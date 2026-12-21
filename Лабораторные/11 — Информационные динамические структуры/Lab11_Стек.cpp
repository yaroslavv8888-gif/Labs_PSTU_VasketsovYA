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

    cout << "Вершина -> ";
    Node* p = top;
    while (p != nullptr)
    {
        cout << '[' << p->key << ']';
        p = p->next;
        if (p != nullptr)
            cout << " -> ";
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

void insertOne(Node*& first, int pos, int value)
{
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
}

void deleteKElements(Node*& first, int pos, int k)
{
    for (int i = 0; i < k; ++i)
        deleteByNum(first, pos);
}

void sortByInsertion(Node* first)
{
    cout << "До сортировки: ";
    printStack(first);

    int step = 0;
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
        cout << "Шаг " << ++step << ": ";
        printStack(first);
    }
}

void demonstrate(Node*& first)
{
    int value, pos, key, k;

    cout << "Введите элемент для вставки в начало: ";
    if (!(cin >> value))
        return;
    insertOne(first, 1, value);
    cout << "После вставки в начало: ";
    printStack(first);

    cout << "Введите элемент для вставки в конец: ";
    if (!(cin >> value))
        return;
    insertOne(first, sizeOf(first) + 1, value);
    cout << "После вставки в конец: ";
    printStack(first);

    cout << "Введите позицию и новый элемент: ";
    if (!(cin >> pos >> value))
        return;
    insertOne(first, pos, value);
    cout << "После вставки по позиции: ";
    printStack(first);

    cout << "Введите искомое значение и новый элемент для вставки до него: ";
    if (!(cin >> key >> value))
        return;
    pos = findPosition(first, key);
    if (pos != 0)
        insertOne(first, pos, value);
    else
        cout << "Элемент не найден" << endl;
    cout << "После вставки до элемента: ";
    printStack(first);

    cout << "Введите искомое значение и новый элемент для вставки после него: ";
    if (!(cin >> key >> value))
        return;
    pos = findPosition(first, key);
    if (pos != 0)
        insertOne(first, pos + 1, value);
    else
        cout << "Элемент не найден" << endl;
    cout << "После вставки после элемента: ";
    printStack(first);

    cout << "Введите позицию и количество добавляемых элементов: ";
    if (!(cin >> pos >> k))
        return;
    addKElements(first, pos, k);
    cout << "После вставки K элементов: ";
    printStack(first);

    cout << "Введите позицию и количество удаляемых элементов: ";
    if (!(cin >> pos >> k))
        return;
    deleteKElements(first, pos, k);
    cout << "После удаления K элементов: ";
    printStack(first);

    sortByInsertion(first);
    cout << "После сортировки вставками: ";
    printStack(first);

    saveToFile(first, "stack.txt");
    deleteStack(first);
    cout << "После очистки: ";
    printStack(first);
    first = loadFromFile("stack.txt");
    cout << "После восстановления: ";
    printStack(first);
}

int main()
{
    int n;
    cout << "Введите количество элементов: ";
    if (!(cin >> n))
        return 1;

    Node* first = makeStack(n);
    cout << "Исходная структура: ";
    printStack(first);

    demonstrate(first);
    deleteStack(first);
    cout << "После удаления: ";
    printStack(first);
    return 0;
}
