#include <iostream>
using namespace std;

int main()
{
    int n;
    if (!(cin >> n) || n <= 0)
        return 0;

    long long* a = new long long[n];
    for (int i = 0; i < n; ++i)
    {
        int x;
        if (!(cin >> x))
        {
            delete[] a;
            return 0;
        }
        a[i] = x;
    }

    for (int i = 0; i < n; ++i)
    {
        if (a[i] % 2 == 0)
        {
            if (i == 0 || i == n - 1)
                a[i] = 0;
            else
                a[i] = a[i - 1] + a[i + 1];
            break;
        }
    }

    for (int i = 0; i < n; ++i)
        cout << a[i] << " ";
    cout << endl;

    delete[] a;
    return 0;
}
