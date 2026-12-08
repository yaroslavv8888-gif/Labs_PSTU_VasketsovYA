#include <iostream>

void task1()
{
    int a = 10, b = 20;
    int& r = a;
    r = b;
    r++;
    std::cout << a << " " << b;
}

void task2()
{
    int a = 12;
    int* ptr = &a;
    int copy = *ptr;
    (*ptr)++;
    std::cout << a << " " << copy;
}

void task3()
{
    int a = 4, b = 9;
    int* p = &a;
    int* q = p;
    int& r = *p;
    p = &b;
    *q += *p;
    *p = r - 3;
    q = p;
    *q += r;
    std::cout << a << " " << b << " " << r;
}

void task4()
{
    int a = 5, b = 8;
    int& r = a;
    int& s = a;
    int copy = a;
    r = b;
    s += 2;
    b = copy;
    std::cout << a << " " << b << " " << r << " " << s << " " << copy;
}

void task5()
{
    int a = 2, b = 5, c = 8;
    int* p = &a;
    int& r = a;
    int copy = *p;
    *p = b;
    p = &c;
    r = *p;
    *p = b + copy;
    p = &b;
    *p = r - copy;
    r++;
    std::cout << a << " " << b << " " << c << " " << copy;
}

int main()
{
    std::cout << "1) ";
    task1();
    std::cout << "\n2) ";
    task2();
    std::cout << "\n3) ";
    task3();
    std::cout << "\n4) ";
    task4();
    std::cout << "\n5) ";
    task5();
    std::cout << '\n';
    return 0;
}
