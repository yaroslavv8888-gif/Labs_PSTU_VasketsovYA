#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    int* a = new int[n];

    for (int i = 0; i < n; ++i) {
        if (!(cin >> a[i])) {
            delete[] a;
            return 0;
        }
    }

    for (int i = 0; i < n - 1; ++i) {
        long long sum = static_cast<long long>(a[i]) + a[i + 1];

        if (sum < 0) {
            cout << sum << '\n';
        }
    }

    delete[] a;
    return 0;
}
