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

// Задаёт пустую очередь, обнуляя размер и указатели на начало и конец.
void initQueue(Queue& q)
{
    q.front = nullptr;
    q.back = nullptr;
    q.size = 0;
}

// Добавляет val в конец очереди и увеличивает её размер.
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

// Извлекает первый элемент очереди в val. Если очередь пуста, возвращает false.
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

// Заполняет очередь n числами в порядке ввода.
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

// Выводит элементы очереди от начала до конца.
void printQueue(const Queue& q)
{
    if (q.front == nullptr)
    {
        cout << "Очередь пустая" << endl;
        return;
    }

    cout << "Начало -> ";
    Node* p = q.front;
    while (p != nullptr)
    {
        cout << '[' << p->key << ']';
        p = p->next;
        if (p != nullptr)
            cout << " -> ";
    }
    cout << " <- Конец" << endl;
}

// Переносит элементы в конец очереди, пропуская элемент с номером pos.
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

// Вставляет в очередь k чисел в порядке ввода, начиная с позиции pos.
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

// Записывает элементы очереди в файл от начала до конца.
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

// Извлекает все элементы очереди и освобождает память узлов.
void deleteQueue(Queue& q)
{
    int x = 0;
    while (pop(q, x))
    {
    }
}

// Восстанавливает очередь из чисел в том порядке, в котором они записаны в файле.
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

// Возвращает номер первого совпадения с value (считая с 1) или 0, если совпадений нет.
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

// Вставляет value на позицию pos, перемещая элементы из начала очереди в конец.
void insertOne(Queue& q, int pos, int value)
{
    int n = q.size;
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
}

// Удаляет k элементов подряд, каждый раз удаляя элемент на позиции pos.
void deleteKElements(Queue& q, int pos, int k)
{
    for (int i = 0; i < k; ++i)
        deleteByNum(q, pos);
}

// Сортирует значения очереди вставками по возрастанию и показывает каждый шаг.
void sortByInsertion(const Queue& q)
{
    Node* first = q.front;
    cout << "До сортировки: ";
    printQueue(q);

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
        printQueue(q);
    }
}

// Показывает вставку, поиск, удаление, сортировку и восстановление очереди из файла.
void demonstrate(Queue& q)
{
    int value, pos, key, k;

    cout << "Введите элемент для вставки в начало: ";
    if (!(cin >> value))
        return;
    insertOne(q, 1, value);
    cout << "После вставки в начало: ";
    printQueue(q);

    cout << "Введите элемент для вставки в конец: ";
    if (!(cin >> value))
        return;
    insertOne(q, q.size + 1, value);
    cout << "После вставки в конец: ";
    printQueue(q);

    cout << "Введите позицию и новый элемент: ";
    if (!(cin >> pos >> value))
        return;
    insertOne(q, pos, value);
    cout << "После вставки по позиции: ";
    printQueue(q);

    cout << "Введите искомое значение и новый элемент для вставки до него: ";
    if (!(cin >> key >> value))
        return;
    pos = findPosition(q.front, key);
    if (pos != 0)
        insertOne(q, pos, value);
    else
        cout << "Элемент не найден" << endl;
    cout << "После вставки до элемента: ";
    printQueue(q);

    cout << "Введите искомое значение и новый элемент для вставки после него: ";
    if (!(cin >> key >> value))
        return;
    pos = findPosition(q.front, key);
    if (pos != 0)
        insertOne(q, pos + 1, value);
    else
        cout << "Элемент не найден" << endl;
    cout << "После вставки после элемента: ";
    printQueue(q);

    cout << "Введите позицию и количество добавляемых элементов: ";
    if (!(cin >> pos >> k))
        return;
    addKElements(q, pos, k);
    cout << "После вставки K элементов: ";
    printQueue(q);

    cout << "Введите позицию и количество удаляемых элементов: ";
    if (!(cin >> pos >> k))
        return;
    deleteKElements(q, pos, k);
    cout << "После удаления K элементов: ";
    printQueue(q);

    sortByInsertion(q);
    cout << "После сортировки вставками: ";
    printQueue(q);

    saveToFile(q, "queue.txt");
    deleteQueue(q);
    cout << "После очистки: ";
    printQueue(q);
    loadFromFile(q, "queue.txt");
    cout << "После восстановления: ";
    printQueue(q);
}

// Создаёт очередь, запускает демонстрацию и освобождает память.
int main()
{
    int n;
    cout << "Введите количество элементов: ";
    if (!(cin >> n))
        return 1;

    Queue q;
    makeQueue(q, n);
    cout << "Исходная структура: ";
    printQueue(q);

    demonstrate(q);
    deleteQueue(q);
    cout << "После удаления: ";
    printQueue(q);
    return 0;
}
