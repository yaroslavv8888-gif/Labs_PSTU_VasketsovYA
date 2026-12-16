#include <iostream>
#include <fstream>

using namespace std;

struct Node
{
    int key;
    Node* next;
};

struct Queue
{
    Node* front;
    Node* back;
    int size;
};

void initQueue(Queue& q)
{
    q.front = nullptr;
    q.back = nullptr;
    q.size = 0;
}

void push(Queue& q, int val)
{
    Node* p = new Node;
    p->key = val;
    p->next = nullptr;

    if (q.back == nullptr)
    {
        q.front = p;
        q.back = p;
    }
    else
    {
        q.back->next = p;
        q.back = p;
    }

    q.size++;
}

bool pop(Queue& q, int& val)
{
    if (q.front == nullptr)
    {
        return false;
    }

    Node* temp = q.front;
    val = temp->key;
    q.front = q.front->next;

    if (q.front == nullptr)
    {
        q.back = nullptr;
    }

    delete temp;
    q.size--;
    return true;
}

void makeQueue(Queue& q, int n)
{
    initQueue(q);
    int x;

    for (int i = 1; i <= n; i++)
    {
        cout << "Введите элемент " << i << ": ";
        cin >> x;
        push(q, x);
    }
}

void printQueue(const Queue& q)
{
    if (q.front == nullptr)
    {
        cout << "Очередь пустая" << endl;
        return;
    }

    Node* p = q.front;
    while (p != nullptr)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void deleteByNum(Queue& q, int pos)
{
    int n = q.size;
    int x;

    for (int i = 1; i <= n; i++)
    {
        pop(q, x);
        if (i != pos)
        {
            push(q, x);
        }
    }
}

void addKElements(Queue& q, int pos, int k)
{
    int n = q.size;
    int x;

    for (int i = 1; i < pos; i++)
    {
        pop(q, x);
        push(q, x);
    }

    for (int i = 1; i <= k; i++)
    {
        cout << "Введите новый элемент " << i << ": ";
        cin >> x;
        push(q, x);
    }

    for (int i = pos; i <= n; i++)
    {
        pop(q, x);
        push(q, x);
    }
}

void saveToFile(const Queue& q, const char* fileName)
{
    ofstream f(fileName);
    Node* p = q.front;
    while (p != nullptr)
    {
        f << p->key << " ";
        p = p->next;
    }
    f.close();
}

void deleteQueue(Queue& q)
{
    int x;
    while (pop(q, x))
    {
    }
}

void loadFromFile(Queue& q, const char* fileName)
{
    initQueue(q);
    ifstream f(fileName);
    int x;

    while (f >> x)
    {
        push(q, x);
    }

    f.close();
}

int main()
{
    Queue q;
    int n, pos, k;

    cout << "Введите количество элементов очереди: ";
    cin >> n;

    makeQueue(q, n);
    cout << "Исходная очередь: ";
    printQueue(q);

    cout << "Введите номер элемента для удаления: ";
    cin >> pos;
    deleteByNum(q, pos);
    cout << "Очередь после удаления: ";
    printQueue(q);

    cout << "Введите номер позиции для добавления: ";
    cin >> pos;
    cout << "Введите количество добавляемых элементов K: ";
    cin >> k;
    addKElements(q, pos, k);
    cout << "Очередь после добавления: ";
    printQueue(q);

    saveToFile(q, "queue.txt");
    deleteQueue(q);
    cout << "После записи в файл и уничтожения: ";
    printQueue(q);

    loadFromFile(q, "queue.txt");
    cout << "Восстановленная из файла очередь: ";
    printQueue(q);

    deleteQueue(q);
    return 0;
}
