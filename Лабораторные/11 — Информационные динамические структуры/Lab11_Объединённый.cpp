#include <iostream>
#include <fstream>

using namespace std;

// ============================================================================
// 1. Односвязный список
// ============================================================================
namespace SinglyList
{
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
        cout << "Введите элемент: ";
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
        cout << "Список пуст!" << endl;
        return;
    }

    Node* p = first;
    while (p != nullptr)
    {
        cout << p->key;
        p = p->next;
        if (p != nullptr)
            cout << ' ';
    }
    cout << endl;
}

// Выводит значения и отмечает символом | конец отсортированной части.
void printSortState(const Node* first, const Node* sortedEnd)
{
    for (const Node* p = first; p != nullptr; p = p->next)
    {
        cout << p->key;
        if (p == sortedEnd)
            cout << " |";
        if (p->next != nullptr)
            cout << ' ';
    }
    cout << endl;
}

// Удаляет узел с номером pos и возвращает указатель на начало списка.
Node* deleteByNum(Node* first, int pos)
{
    if (first == nullptr || pos < 1)
        return first;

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
        return first;

    Node* temp = p->next;
    p->next = temp->next;
    delete temp;

    return first;
}

// Вставляет в односвязный список k чисел в порядке ввода, начиная с позиции pos.
Node* addKElements(Node* first, int pos, int k)
{
    if (k <= 0)
        return first;

    Node* newFirst = nullptr;
    Node* newLast = nullptr;

    for (int i = 1; i <= k; i++)
    {
        Node* p = new Node{};
        cout << "Введите элемент: ";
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

    if (pos <= 1 || first == nullptr)
    {
        newLast->next = first;
        first = newFirst;
    }
    else
    {
        Node* prev = first;
        for (int i = 1; i < pos - 1 && prev->next != nullptr; i++)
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
    for (int i = 1; i < pos && next != nullptr; ++i)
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
    cout << "Сортировка односвязного списка по возрастанию:" << endl;
    if (first == nullptr)
    {
        cout << "Список пуст!" << endl;
        return;
    }

    printSortState(first, first);

    for (Node* current = first->next; current != nullptr; current = current->next)
    {
        int value = current->key;
        Node* p = first;
        while (p != current && p->key <= value)
            p = p->next;

        while (p != current)
        {
            int nextValue = p->key;
            p->key = value;
            value = nextValue;
            p = p->next;
        }
        current->key = value;
        printSortState(first, current);
    }
}

// Показывает вставку, поиск, удаление, сортировку и восстановление списка из файла.
void demonstrate(Node*& first)
{
    int value, pos, index, key, k;

    cout << endl << "Добавление в начало:" << endl;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    insertOne(first, 1, value);
    printList(first);

    cout << endl << "Добавление в конец:" << endl;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    insertOne(first, sizeOf(first) + 1, value);
    printList(first);

    cout << endl << "Добавление по индексу:" << endl;
    cout << "Введите индекс: ";
    if (!(cin >> index))
        return;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    if (index >= 0 && index <= sizeOf(first))
        insertOne(first, index + 1, value);
    else
        cout << "Некорректный индекс!" << endl;
    printList(first);

    cout << endl << "Удаление K элементов:" << endl;
    cout << "Номер элемента для удаления: ";
    if (!(cin >> pos))
        return;
    cout << "Количество элементов K: ";
    if (!(cin >> k))
        return;
    deleteKElements(first, pos, k);
    cout << "После удаления: ";
    printList(first);

    cout << endl << "Добавление перед элементом:" << endl;
    cout << "Введите ключ: ";
    if (!(cin >> key))
        return;
    cout << "Введите новый элемент: ";
    if (!(cin >> value))
        return;
    pos = findPosition(first, key);
    if (pos != 0)
        insertOne(first, pos, value);
    else
        cout << "Элемент не найден!" << endl;
    printList(first);

    cout << endl << "Добавление после элемента:" << endl;
    cout << "Введите ключ: ";
    if (!(cin >> key))
        return;
    cout << "Введите новый элемент: ";
    if (!(cin >> value))
        return;
    pos = findPosition(first, key);
    if (pos != 0)
        insertOne(first, pos + 1, value);
    else
        cout << "Элемент не найден!" << endl;
    printList(first);

    cout << endl << "Добавление K элементов:" << endl;
    cout << "Номер позиции для добавления: ";
    if (!(cin >> pos))
        return;
    cout << "Количество элементов K: ";
    if (!(cin >> k))
        return;
    first = addKElements(first, pos, k);
    cout << "После добавления: ";
    printList(first);

    cout << endl;
    sortByInsertion(first);
    cout << "Итоговый список: ";
    printList(first);

    saveToFile(first, "list.txt");
    cout << "Список записан в файл!" << endl;
    first = deleteList(first);
    cout << "После уничтожения: ";
    printList(first);
    first = loadFromFile("list.txt");
    cout << "Список восстановлен!" << endl;
    cout << "После восстановления: ";
    printList(first);
}

// Создаёт односвязный список, запускает демонстрацию и освобождает память.
void run()
{
    int n;
    cout << "Количество элементов: ";
    if (!(cin >> n))
        return;

    Node* first = makeList(n);
    cout << "Исходный список: ";
    printList(first);

    demonstrate(first);
    first = deleteList(first);
}
} // namespace SinglyList

// ============================================================================
// 2. Двусвязный список
// ============================================================================
namespace DoublyList
{
struct Node
{
    int key;
    Node* prev;
    Node* next;
};

// Создаёт двусвязный список из n введённых чисел и возвращает указатель на первый узел.
Node* makeList(int n)
{
    Node* first = nullptr;
    Node* last = nullptr;

    for (int i = 1; i <= n; i++)
    {
        Node* p = new Node{};
        cout << "Введите элемент: ";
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

// Выводит элементы списка от первого узла до последнего.
void printList(Node* first)
{
    if (first == nullptr)
    {
        cout << "Список пуст!" << endl;
        return;
    }

    Node* p = first;
    while (p != nullptr)
    {
        cout << p->key;
        p = p->next;
        if (p != nullptr)
            cout << ' ';
    }
    cout << endl;
}

// Выводит значения и отмечает символом | конец отсортированной части.
void printSortState(const Node* first, const Node* sortedEnd)
{
    for (const Node* p = first; p != nullptr; p = p->next)
    {
        cout << p->key;
        if (p == sortedEnd)
            cout << " |";
        if (p->next != nullptr)
            cout << ' ';
    }
    cout << endl;
}

// Удаляет узел с номером pos и обновляет ссылки prev и next у соседей.
Node* deleteByNum(Node* first, int pos)
{
    if (first == nullptr || pos < 1)
        return first;

    Node* p = first;
    for (int i = 1; i < pos && p != nullptr; i++)
    {
        p = p->next;
    }

    if (p == nullptr)
        return first;

    if (p->prev != nullptr)
        p->prev->next = p->next;
    else
        first = p->next;

    if (p->next != nullptr)
        p->next->prev = p->prev;

    delete p;
    return first;
}

// Вставляет в двусвязный список k чисел в порядке ввода, начиная с позиции pos.
Node* addKElements(Node* first, int pos, int k)
{
    if (k <= 0)
        return first;

    Node* newFirst = nullptr;
    Node* newLast = nullptr;

    for (int i = 1; i <= k; i++)
    {
        Node* item = new Node{};
        cout << "Введите элемент: ";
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

    if (pos <= 1 || first == nullptr)
    {
        newLast->next = first;
        if (first != nullptr)
            first->prev = newLast;
        first = newFirst;
    }
    else
    {
        Node* p = first;
        for (int i = 1; i < pos - 1 && p->next != nullptr; i++)
        {
            p = p->next;
        }

        Node* after = p->next;
        p->next = newFirst;
        newFirst->prev = p;
        newLast->next = after;

        if (after != nullptr)
            after->prev = newLast;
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

// Восстанавливает двусвязный список из чисел в том порядке, в котором они записаны в файле.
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
    for (int i = 1; i < pos && next != nullptr; ++i)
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
    cout << "Сортировка двусвязного списка по возрастанию:" << endl;
    if (first == nullptr)
    {
        cout << "Список пуст!" << endl;
        return;
    }

    printSortState(first, first);

    for (Node* current = first->next; current != nullptr; current = current->next)
    {
        int value = current->key;
        Node* p = first;
        while (p != current && p->key <= value)
            p = p->next;

        while (p != current)
        {
            int nextValue = p->key;
            p->key = value;
            value = nextValue;
            p = p->next;
        }
        current->key = value;
        printSortState(first, current);
    }
}

// Показывает вставку, поиск, удаление, сортировку и восстановление списка из файла.
void demonstrate(Node*& first)
{
    int value, pos, index, key, k;

    cout << endl << "Добавление в начало:" << endl;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    insertOne(first, 1, value);
    printList(first);

    cout << endl << "Добавление в конец:" << endl;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    insertOne(first, sizeOf(first) + 1, value);
    printList(first);

    cout << endl << "Добавление по индексу:" << endl;
    cout << "Введите индекс: ";
    if (!(cin >> index))
        return;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    if (index >= 0 && index <= sizeOf(first))
        insertOne(first, index + 1, value);
    else
        cout << "Некорректный индекс!" << endl;
    printList(first);

    cout << endl << "Удаление K элементов:" << endl;
    cout << "Номер элемента для удаления: ";
    if (!(cin >> pos))
        return;
    cout << "Количество элементов K: ";
    if (!(cin >> k))
        return;
    deleteKElements(first, pos, k);
    cout << "После удаления: ";
    printList(first);

    cout << endl << "Добавление перед элементом:" << endl;
    cout << "Введите ключ: ";
    if (!(cin >> key))
        return;
    cout << "Введите новый элемент: ";
    if (!(cin >> value))
        return;
    pos = findPosition(first, key);
    if (pos != 0)
        insertOne(first, pos, value);
    else
        cout << "Элемент не найден!" << endl;
    printList(first);

    cout << endl << "Добавление после элемента:" << endl;
    cout << "Введите ключ: ";
    if (!(cin >> key))
        return;
    cout << "Введите новый элемент: ";
    if (!(cin >> value))
        return;
    pos = findPosition(first, key);
    if (pos != 0)
        insertOne(first, pos + 1, value);
    else
        cout << "Элемент не найден!" << endl;
    printList(first);

    cout << endl << "Добавление K элементов:" << endl;
    cout << "Номер позиции для добавления: ";
    if (!(cin >> pos))
        return;
    cout << "Количество элементов K: ";
    if (!(cin >> k))
        return;
    first = addKElements(first, pos, k);
    cout << "После добавления: ";
    printList(first);

    cout << endl;
    sortByInsertion(first);
    cout << "Итоговый список: ";
    printList(first);

    saveToFile(first, "doubly_list.txt");
    cout << "Список записан в файл!" << endl;
    first = deleteList(first);
    cout << "После уничтожения: ";
    printList(first);
    first = loadFromFile("doubly_list.txt");
    cout << "Список восстановлен!" << endl;
    cout << "После восстановления: ";
    printList(first);
}

// Создаёт двусвязный список, запускает демонстрацию и освобождает память.
void run()
{
    int n;
    cout << "Количество элементов: ";
    if (!(cin >> n))
        return;

    Node* first = makeList(n);
    cout << "Исходный список: ";
    printList(first);

    demonstrate(first);
    first = deleteList(first);
}
} // namespace DoublyList

// ============================================================================
// 3. Стек (LIFO)
// ============================================================================
namespace StackDS
{
struct Node
{
    int key;
    Node* next;
};

// Помещает val на вершину стека.
void push(Node*& top, int val)
{
    Node* p = new Node{};
    p->key = val;
    p->next = top;
    top = p;
}

// Снимает верхний элемент стека и записывает его в val. Если стек пуст, возвращает false.
bool pop(Node*& top, int& val)
{
    if (top == nullptr)
        return false;

    Node* temp = top;
    val = temp->key;
    top = top->next;
    delete temp;
    return true;
}

// Создаёт стек из n чисел. Последнее введённое число оказывается на вершине.
Node* makeStack(int n)
{
    Node* top = nullptr;
    int x = 0;

    for (int i = 1; i <= n; i++)
    {
        cout << "Введите элемент: ";
        cin >> x;
        push(top, x);
    }

    return top;
}

// Выводит элементы стека от вершины к основанию.
void printStack(Node* top)
{
    if (top == nullptr)
    {
        cout << "Стек пуст!" << endl;
        return;
    }

    Node* p = top;
    while (p != nullptr)
    {
        cout << p->key;
        p = p->next;
        if (p != nullptr)
            cout << ' ';
    }
    cout << endl;
}

// Выводит значения и отмечает символом | конец отсортированной части.
void printSortState(const Node* first, const Node* sortedEnd)
{
    for (const Node* p = first; p != nullptr; p = p->next)
    {
        cout << p->key;
        if (p == sortedEnd)
            cout << " |";
        if (p->next != nullptr)
            cout << ' ';
    }
    cout << endl;
}

// Удаляет элемент с номером pos от вершины, временно снимая элементы над ним.
void deleteByNum(Node*& top, int pos)
{
    if (top == nullptr || pos < 1)
        return;

    Node* temp = nullptr;
    int x = 0;

    for (int i = 1; i < pos && pop(top, x); i++)
    {
        push(temp, x);
    }

    pop(top, x);

    while (pop(temp, x))
    {
        push(top, x);
    }
}

// Вставляет в стек k чисел в порядке ввода, начиная с позиции pos.
void addKElements(Node*& top, int pos, int k)
{
    if (k <= 0)
        return;

    Node* temp = nullptr;
    int x = 0;

    for (int i = 1; i < pos && pop(top, x); i++)
    {
        push(temp, x);
    }

    Node* newItems = nullptr;
    for (int i = 1; i <= k; i++)
    {
        cout << "Введите элемент: ";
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

// Записывает элементы стека в файл от вершины к основанию.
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

// Снимает все элементы с вершины стека и освобождает память узлов.
void deleteStack(Node*& top)
{
    int x = 0;
    while (pop(top, x))
    {
    }
}

// Восстанавливает стек через вспомогательный стек, сохраняя порядок из файла.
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

// Возвращает количество элементов стека.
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

// Вставляет value на позицию pos от вершины с помощью временного стека.
void insertOne(Node*& first, int pos, int value)
{
    Node* temp = nullptr;
    int x = 0;
    for (int i = 1; i < pos && pop(first, x); ++i)
    {
        push(temp, x);
    }
    push(first, value);
    while (pop(temp, x))
        push(first, x);
}

// Удаляет k элементов подряд, каждый раз удаляя элемент на позиции pos.
void deleteKElements(Node*& first, int pos, int k)
{
    for (int i = 0; i < k; ++i)
        deleteByNum(first, pos);
}

// Сортирует значения стека вставками по возрастанию и показывает каждый шаг.
void sortByInsertion(Node* first)
{
    cout << "Сортировка стека по возрастанию:" << endl;
    if (first == nullptr)
    {
        cout << "Стек пуст!" << endl;
        return;
    }

    printSortState(first, first);

    for (Node* current = first->next; current != nullptr; current = current->next)
    {
        int value = current->key;
        Node* p = first;
        while (p != current && p->key <= value)
            p = p->next;

        while (p != current)
        {
            int nextValue = p->key;
            p->key = value;
            value = nextValue;
            p = p->next;
        }
        current->key = value;
        printSortState(first, current);
    }
}

// Показывает вставку, поиск, удаление, сортировку и восстановление стека из файла.
void demonstrate(Node*& first)
{
    int value, pos, index, key, k;

    cout << endl << "Добавление в начало:" << endl;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    insertOne(first, 1, value);
    printStack(first);

    cout << endl << "Добавление в конец:" << endl;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    insertOne(first, sizeOf(first) + 1, value);
    printStack(first);

    cout << endl << "Добавление по индексу:" << endl;
    cout << "Введите индекс: ";
    if (!(cin >> index))
        return;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    if (index >= 0 && index <= sizeOf(first))
        insertOne(first, index + 1, value);
    else
        cout << "Некорректный индекс!" << endl;
    printStack(first);

    cout << endl << "Удаление K элементов:" << endl;
    cout << "Номер элемента для удаления: ";
    if (!(cin >> pos))
        return;
    cout << "Количество элементов K: ";
    if (!(cin >> k))
        return;
    deleteKElements(first, pos, k);
    cout << "После удаления: ";
    printStack(first);

    cout << endl << "Добавление перед элементом:" << endl;
    cout << "Введите ключ: ";
    if (!(cin >> key))
        return;
    cout << "Введите новый элемент: ";
    if (!(cin >> value))
        return;
    pos = findPosition(first, key);
    if (pos != 0)
        insertOne(first, pos, value);
    else
        cout << "Элемент не найден!" << endl;
    printStack(first);

    cout << endl << "Добавление после элемента:" << endl;
    cout << "Введите ключ: ";
    if (!(cin >> key))
        return;
    cout << "Введите новый элемент: ";
    if (!(cin >> value))
        return;
    pos = findPosition(first, key);
    if (pos != 0)
        insertOne(first, pos + 1, value);
    else
        cout << "Элемент не найден!" << endl;
    printStack(first);

    cout << endl << "Добавление K элементов:" << endl;
    cout << "Номер позиции для добавления: ";
    if (!(cin >> pos))
        return;
    cout << "Количество элементов K: ";
    if (!(cin >> k))
        return;
    addKElements(first, pos, k);
    cout << "После добавления: ";
    printStack(first);

    cout << endl;
    sortByInsertion(first);
    cout << "Итоговый стек: ";
    printStack(first);

    saveToFile(first, "stack.txt");
    cout << "Стек записан в файл!" << endl;
    deleteStack(first);
    cout << "После уничтожения: ";
    printStack(first);
    first = loadFromFile("stack.txt");
    cout << "Стек восстановлен!" << endl;
    cout << "После восстановления: ";
    printStack(first);
}

// Создаёт стек, запускает демонстрацию и освобождает память.
void run()
{
    int n;
    cout << "Количество элементов: ";
    if (!(cin >> n))
        return;

    Node* first = makeStack(n);
    cout << "Исходный стек: ";
    printStack(first);

    demonstrate(first);
    deleteStack(first);
}
} // namespace StackDS

// ============================================================================
// 4. Очередь (FIFO)
// ============================================================================
namespace QueueDS
{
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
        return false;

    Node* temp = q.front;
    val = temp->key;
    q.front = q.front->next;

    if (q.front == nullptr)
        q.back = nullptr;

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
        cout << "Введите элемент: ";
        cin >> x;
        push(q, x);
    }
}

// Выводит элементы очереди от начала до конца.
void printQueue(const Queue& q)
{
    if (q.front == nullptr)
    {
        cout << "Очередь пуста!" << endl;
        return;
    }

    Node* p = q.front;
    while (p != nullptr)
    {
        cout << p->key;
        p = p->next;
        if (p != nullptr)
            cout << ' ';
    }
    cout << endl;
}

// Выводит значения и отмечает символом | конец отсортированной части.
void printSortState(const Node* first, const Node* sortedEnd)
{
    for (const Node* p = first; p != nullptr; p = p->next)
    {
        cout << p->key;
        if (p == sortedEnd)
            cout << " |";
        if (p->next != nullptr)
            cout << ' ';
    }
    cout << endl;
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
            push(q, x);
    }
}

// Вставляет в очередь k чисел в порядке ввода, начиная с позиции pos.
void addKElements(Queue& q, int pos, int k)
{
    if (k <= 0)
        return;

    int n = q.size;
    if (pos < 1)
        pos = 1;
    if (pos > n + 1)
        pos = n + 1;

    int x = 0;

    for (int i = 1; i < pos; i++)
    {
        pop(q, x);
        push(q, x);
    }

    for (int i = 1; i <= k; i++)
    {
        cout << "Введите элемент: ";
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
    cout << "Сортировка очереди по возрастанию:" << endl;
    if (first == nullptr)
    {
        cout << "Очередь пуста!" << endl;
        return;
    }

    printSortState(first, first);

    for (Node* current = first->next; current != nullptr; current = current->next)
    {
        int value = current->key;
        Node* p = first;
        while (p != current && p->key <= value)
            p = p->next;

        while (p != current)
        {
            int nextValue = p->key;
            p->key = value;
            value = nextValue;
            p = p->next;
        }
        current->key = value;
        printSortState(first, current);
    }
}

// Показывает вставку, поиск, удаление, сортировку и восстановление очереди из файла.
void demonstrate(Queue& q)
{
    int value, pos, index, key, k;

    cout << endl << "Добавление в начало:" << endl;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    insertOne(q, 1, value);
    printQueue(q);

    cout << endl << "Добавление в конец:" << endl;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    insertOne(q, q.size + 1, value);
    printQueue(q);

    cout << endl << "Добавление по индексу:" << endl;
    cout << "Введите индекс: ";
    if (!(cin >> index))
        return;
    cout << "Введите элемент: ";
    if (!(cin >> value))
        return;
    if (index >= 0 && index <= q.size)
        insertOne(q, index + 1, value);
    else
        cout << "Некорректный индекс!" << endl;
    printQueue(q);

    cout << endl << "Удаление K элементов:" << endl;
    cout << "Номер элемента для удаления: ";
    if (!(cin >> pos))
        return;
    cout << "Количество элементов K: ";
    if (!(cin >> k))
        return;
    deleteKElements(q, pos, k);
    cout << "После удаления: ";
    printQueue(q);

    cout << endl << "Добавление перед элементом:" << endl;
    cout << "Введите ключ: ";
    if (!(cin >> key))
        return;
    cout << "Введите новый элемент: ";
    if (!(cin >> value))
        return;
    pos = findPosition(q.front, key);
    if (pos != 0)
        insertOne(q, pos, value);
    else
        cout << "Элемент не найден!" << endl;
    printQueue(q);

    cout << endl << "Добавление после элемента:" << endl;
    cout << "Введите ключ: ";
    if (!(cin >> key))
        return;
    cout << "Введите новый элемент: ";
    if (!(cin >> value))
        return;
    pos = findPosition(q.front, key);
    if (pos != 0)
        insertOne(q, pos + 1, value);
    else
        cout << "Элемент не найден!" << endl;
    printQueue(q);

    cout << endl << "Добавление K элементов:" << endl;
    cout << "Номер позиции для добавления: ";
    if (!(cin >> pos))
        return;
    cout << "Количество элементов K: ";
    if (!(cin >> k))
        return;
    addKElements(q, pos, k);
    cout << "После добавления: ";
    printQueue(q);

    cout << endl;
    sortByInsertion(q);
    cout << "Итоговая очередь: ";
    printQueue(q);

    saveToFile(q, "queue.txt");
    cout << "Очередь записана в файл!" << endl;
    deleteQueue(q);
    cout << "После уничтожения: ";
    printQueue(q);
    loadFromFile(q, "queue.txt");
    cout << "Очередь восстановлена!" << endl;
    cout << "После восстановления: ";
    printQueue(q);
}

// Создаёт очередь, запускает демонстрацию и освобождает память.
void run()
{
    int n;
    cout << "Количество элементов: ";
    if (!(cin >> n))
        return;

    Queue q;
    makeQueue(q, n);
    cout << "Исходная очередь: ";
    printQueue(q);

    demonstrate(q);
    deleteQueue(q);
}
} // namespace QueueDS

// ============================================================================
// Главное меню
// ============================================================================
// Выводит меню и запускает работу с выбранной структурой до выхода из программы.
int main()
{
    int choice = 0;
    while (true)
    {
        cout << "Выберите структуру данных:" << endl;
        cout << "1 - Односвязный список" << endl;
        cout << "2 - Двусвязный список" << endl;
        cout << "3 - Стек" << endl;
        cout << "4 - Очередь" << endl;
        cout << "0 - Выход" << endl;
        cout << "Ваш выбор: ";

        if (!(cin >> choice) || choice == 0)
            break;

        cout << endl;
        switch (choice)
        {
        case 1:
            SinglyList::run();
            break;
        case 2:
            DoublyList::run();
            break;
        case 3:
            StackDS::run();
            break;
        case 4:
            QueueDS::run();
            break;
        default:
            cout << "Некорректный выбор!" << endl;
            break;
        }
        cout << endl;
    }

    return 0;
}
