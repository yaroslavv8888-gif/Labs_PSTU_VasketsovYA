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
    Node* p = new Node;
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
    int x;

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
    int x;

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
    int x;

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
    int x;
    while (pop(top, x))
    {
    }
}

Node* loadFromFile(const char* fileName)
{
    ifstream f(fileName);
    Node* temp = nullptr;
    int x;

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

int main()
{
    int n, pos, k;

    cout << "Введите количество элементов стека: ";
    cin >> n;

    Node* st = makeStack(n);
    cout << "Исходный стек (от вершины): ";
    printStack(st);

    cout << "Введите номер элемента для удаления (от вершины): ";
    cin >> pos;
    deleteByNum(st, pos);
    cout << "Стек после удаления: ";
    printStack(st);

    cout << "Введите номер позиции для добавления (от вершины): ";
    cin >> pos;
    cout << "Введите количество добавляемых элементов K: ";
    cin >> k;
    addKElements(st, pos, k);
    cout << "Стек после добавления: ";
    printStack(st);

    saveToFile(st, "stack.txt");
    deleteStack(st);
    cout << "После записи в файл и уничтожения: ";
    printStack(st);

    st = loadFromFile("stack.txt");
    cout << "Восстановленный из файла стек: ";
    printStack(st);

    deleteStack(st);
    return 0;
}
