#include <iostream>
#include <fstream>

using namespace std;

struct Node
{
    int key;
    Node* next;
};

// Создаёт односвязный список из n введённых чисел и возвращает указатель на первый узел.
Node* makeList(int n)
{
    Node* first = nullptr;
    Node* last = nullptr;

    for (int i = 1; i <= n; i++)
    {
        Node* p = new Node{};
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

// Выводит элементы списка от первого узла до последнего.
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
        cout << '[' << p->key << ']';
        p = p->next;
        if (p != nullptr)
            cout << " -> ";
    }
    cout << endl;
}

// Удаляет узел с номером pos и возвращает указатель на начало списка.
Node* deleteByNum(Node* first, int pos)
{
    if (pos == 1)
    {
        Node* temp = first;
        first = first->next;
        delete temp;
        return first;
    }

    Node* p = first;
    for (int i = 1; i < pos - 1; i++)
    {
        p = p->next;
    }

    Node* temp = p->next;
    p->next = temp->next;
    delete temp;

    return first;
}

// Вставляет в односвязный список k чисел в порядке ввода, начиная с позиции pos.
Node* addKElements(Node* first, int pos, int k)
{
    Node* newFirst = nullptr;
    Node* newLast = nullptr;

    for (int i = 1; i <= k; i++)
    {
        Node* p = new Node{};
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
        Node* prev = first;
        for (int i = 1; i < pos - 1; i++)
        {
            prev = prev->next;
        }

        newLast->next = prev->next;
        prev->next = newFirst;
    }

    return first;
}

// Записывает элементы списка в файл от начала до конца.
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

// Освобождает память всех узлов списка и возвращает nullptr.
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

// Восстанавливает односвязный список из чисел в том порядке, в котором они записаны в файле.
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

// Возвращает количество элементов списка.
int sizeOf(const Node* first)
{
    int n = 0;
    for (const Node* p = first; p != nullptr; p = p->next)
        ++n;
    return n;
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

// Вставляет узел со значением value на позицию pos и при необходимости меняет начало списка.
void insertOne(Node*& first, int pos, int value)
{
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
    if (prev == nullptr)
        first = p;
    else
        prev->next = p;
}

// Удаляет k элементов подряд, каждый раз удаляя элемент на позиции pos.
void deleteKElements(Node*& first, int pos, int k)
{
    for (int i = 0; i < k; ++i)
        first = deleteByNum(first, pos);
}

// Сортирует значения списка вставками по возрастанию и показывает каждый шаг.
void sortByInsertion(Node* first)
{
    cout << "До сортировки: ";
    printList(first);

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
        printList(first);
    }
}

// Показывает вставку, поиск, удаление, сортировку и восстановление списка из файла.
void demonstrate(Node*& first)
{
    int value, pos, key, k;

    cout << "Введите элемент для вставки в начало: ";
    if (!(cin >> value))
        return;
    insertOne(first, 1, value);
    cout << "После вставки в начало: ";
    printList(first);

    cout << "Введите элемент для вставки в конец: ";
    if (!(cin >> value))
        return;
    insertOne(first, sizeOf(first) + 1, value);
    cout << "После вставки в конец: ";
    printList(first);

    cout << "Введите позицию и новый элемент: ";
    if (!(cin >> pos >> value))
        return;
    insertOne(first, pos, value);
    cout << "После вставки по позиции: ";
    printList(first);

    cout << "Введите искомое значение и новый элемент для вставки до него: ";
    if (!(cin >> key >> value))
        return;
    pos = findPosition(first, key);
    if (pos != 0)
        insertOne(first, pos, value);
    else
        cout << "Элемент не найден" << endl;
    cout << "После вставки до элемента: ";
    printList(first);

    cout << "Введите искомое значение и новый элемент для вставки после него: ";
    if (!(cin >> key >> value))
        return;
    pos = findPosition(first, key);
    if (pos != 0)
        insertOne(first, pos + 1, value);
    else
        cout << "Элемент не найден" << endl;
    cout << "После вставки после элемента: ";
    printList(first);

    cout << "Введите позицию и количество добавляемых элементов: ";
    if (!(cin >> pos >> k))
        return;
    first = addKElements(first, pos, k);
    cout << "После вставки K элементов: ";
    printList(first);

    cout << "Введите позицию и количество удаляемых элементов: ";
    if (!(cin >> pos >> k))
        return;
    deleteKElements(first, pos, k);
    cout << "После удаления K элементов: ";
    printList(first);

    sortByInsertion(first);
    cout << "После сортировки вставками: ";
    printList(first);

    saveToFile(first, "list.txt");
    first = deleteList(first);
    cout << "После очистки: ";
    printList(first);
    first = loadFromFile("list.txt");
    cout << "После восстановления: ";
    printList(first);
}

// Создаёт односвязный список, запускает демонстрацию и освобождает память.
int main()
{
    int n;
    cout << "Введите количество элементов: ";
    if (!(cin >> n))
        return 1;

    Node* first = makeList(n);
    cout << "Исходная структура: ";
    printList(first);

    demonstrate(first);
    first = deleteList(first);
    cout << "После удаления: ";
    printList(first);
    return 0;
}
