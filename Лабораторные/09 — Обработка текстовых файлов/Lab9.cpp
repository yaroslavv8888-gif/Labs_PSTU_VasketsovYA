#include <iostream> 
#include <fstream>
#include <cstdio>
#include <string>
using namespace std;
int main() 
{
    ifstream File1;
    ofstream File2;
    File1.open("F1.txt");
    File2.open("F2.txt");
    int number = 0;
    string line;
    while(getline(File1, line))
        {
            ++number;
            if (number >= 4)
                {
                    File2 << line << endl;
                }
        }
    File2.close();
    File1.close();
    ifstream resFile2;
    resFile2.open("F2.txt");
    string wrd, lwrd;
    while(resFile2 >> wrd)
        {
            lwrd = wrd;
        }
    cout << "Колличество букв в последнем слове ";
    cout << lwrd.size();
     resFile2.close();
    return 0;
}