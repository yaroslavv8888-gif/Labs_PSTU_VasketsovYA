#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    getline(cin, s);

    bool ok = true;

    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            t += c;
        } else {
            if (t.size() == 0) {
                ok = false;
                break;
            }

            auto i = t.size() - 1;
            char p = t[i];

            if ((p == '(' && c == ')') ||
                (p == '[' && c == ']') ||
                (p == '{' && c == '}')) {
                t.erase(i, 1);
            } else {
                ok = false;
                break;
            }
        }
    }

    if (ok && t.size() == 0) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }

    return 0;
}
