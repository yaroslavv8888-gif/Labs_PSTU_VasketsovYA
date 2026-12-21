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
    Node* p = new Node{};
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
    int x = 0;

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
    int x = 0;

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
    int x = 0;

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
    int x = 0;
    while (pop(q, x))
    {
    }
}

void loadFromFile(Queue& q, const char* fileName)
{
    initQueue(q);
    ifstream f(fileName);
    int x = 0;

    while (f >> x)
    {
        push(q, x);
    }

    f.close();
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

bool insertOne(Queue& q, int pos, int value)
{
    int n = q.size;
    if (pos < 1 || pos - 1 > n)
        return false;

    int x = 0;
    for (int i = 1; i < pos; ++i)
    {
        pop(q, x);
        push(q, x);
    }
    push(q, value);
    for (int i = pos; i <= n; ++i)
    {
        pop(q, x);
        push(q, x);
    }
    return true;
}

bool deleteKElements(Queue& q, int pos, int k)
{
    int n = q.size;
    if (pos < 1 || pos > n || k < 1 || k > n - pos + 1)
        return false;

    for (int i = 0; i < k; ++i)
        deleteByNum(q, pos);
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

    Queue q;
    makeQueue(q, n);
    if (!cin)
    {
        deleteQueue(q);
        return 1;
    }
    cout << "Исходная структура: ";
    printQueue(q);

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
            pos = command == 1 ? 1 : sizeOf(q.front) + 1;
            if (command == 3)
            {
                cout << "Введите позицию: ";
                cin >> pos;
            }
            cout << "Введите новый элемент: ";
            if (!(cin >> value))
                break;
            ok = insertOne(q, pos, value);
            break;
        case 4:
        case 5:
            cout << "Введите значение для поиска и новый элемент: ";
            if (!(cin >> pos >> value))
                break;
            pos = findPosition(q.front, pos);
            ok = pos != 0 && insertOne(q, pos + (command == 5), value);
            break;
        case 6:
            cout << "Введите позицию и количество элементов: ";
            if (!(cin >> pos >> k))
                break;
            ok = pos >= 1 && pos - 1 <= sizeOf(q.front) && k > 0;
            if (ok)
                addKElements(q, pos, k);
            break;
        case 7:
            cout << "Введите позицию и количество элементов: ";
            if (!(cin >> pos >> k))
                break;
            ok = deleteKElements(q, pos, k);
            break;
        case 8:
            sortByInsertion(q.front);
            break;
        case 9:
            saveToFile(q, "queue.txt");
            deleteQueue(q);
            cout << "После очистки: ";
            printQueue(q);
            loadFromFile(q, "queue.txt");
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
        printQueue(q);
    }

    deleteQueue(q);
    cout << "После удаления: ";
    printQueue(q);
    return 0;
}
