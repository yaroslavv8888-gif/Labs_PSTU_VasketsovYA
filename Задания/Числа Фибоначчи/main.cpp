#include <iostream>
using namespace std;
int feb(int a)
{
    if (a < 2) return a;
    return feb(a - 1) + feb(a - 2);
}
int main()
{
    int n;
    cin >> n;
    cout << feb(n) << endl;
    return 0;
}
