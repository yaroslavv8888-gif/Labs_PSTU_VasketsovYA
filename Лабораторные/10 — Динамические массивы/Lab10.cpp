#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime> 
using namespace std;

int main()
{
    srand(time(nullptr));
    cout << "Укажите размер массива ";
    int n; 
    cin >> n; 
    int* m = new int[n];
    cout << "Массив: ";
    for(int i = 0; i < n; ++i)
        {
            m[i] = rand() % 100 - 49;
            cout << m[i] << " ";
        }
    cout << endl;
    cout << "Напишите элемент чтобы удалить из массива с заданным номером "; 
    int z; 
    cin >> z;
    cout << "Напишите сколько элементов добавить "; 
    int x; 
    cin >> x;
    cout << "Готовый массив "; 
    int* a = new int[n - 1 + x];
    int j = 0;
    for(int i = 0; i < n; ++i)
        {
            if(i + 1 == z)
                {
                    for(int k = 0; k < x; ++k)
                        {   
                            a[j] = rand() % 100 - 49;
                            ++j;
                        }
                }
            else
                {  
                    a[j] = m[i];
                    ++j;
                }
        }
    for(int i = 0; i < j; ++i)
        cout << a[i] << " ";

    delete[] a;
    a = nullptr;

    delete[] m;
    m = nullptr;
    return 0;
}

