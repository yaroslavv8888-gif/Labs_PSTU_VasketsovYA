#include <cstdlib>
#include <iostream>
using namespace std;

const int razmer = 8;
int koroleva[razmer];
int resheniya = 0;

void pechatDoski()
{
    for (int stroka = 0; stroka < razmer; ++stroka) {
        for (int stolbec = 0; stolbec < razmer; ++stolbec) {
            if (koroleva[stroka] == stolbec) {
                cout << '1';
            } else {
                cout << '0';
            }
        }
        cout << '\n';
    }
    cout << '\n';
}

bool mozhno(int ryd, int stolbec)
{
    for (int stroka = 0; stroka < ryd; ++stroka) {
        int staryiStolbec = koroleva[stroka];

        if (stolbec == staryiStolbec) {
            return false;
        }

        int poStrokam = ryd - stroka;
        int poStolbcam = abs(stolbec - staryiStolbec);

        if (poStrokam == poStolbcam) {
            return false;
        }
    }

    return true;
}

void postavit(int ryd)
{
    if (ryd == razmer) {
        ++resheniya;
        cout << "Решение " << resheniya << '\n';
        pechatDoski();
        return;
    }

    for (int stolbec = 0; stolbec < razmer; ++stolbec) {
        if (!mozhno(ryd, stolbec)) {
            continue;
        }

        koroleva[ryd] = stolbec;
        postavit(ryd + 1);
        koroleva[ryd] = -1;
    }
}

int main()
{
    for (int stroka = 0; stroka < razmer; ++stroka) {
        koroleva[stroka] = -1;
    }

    postavit(0);
    cout << "Всего решений " << resheniya << '\n';
}
