#include <iostream> 
#include <fstream>
#include <cstdio>
#include <string>
using namespace std;
int main() 
{
    struct Person 
        {
            char Name[120];
            char add[160];
            char phone[32];
            int age;
        };
    const int n = 5;
    Person M[n]
        {
            {"Иванов Иван Петрович",       "ул. Лесная, д. 5",    "+7 000 000-00-01", 19},
            {"Смирнова Анна Олеговна",    "ул. Садовая, д. 12",  "+7 000 000-00-02", 20},
            {"Кузнецов Максим Ильич",     "ул. Полевая, д. 8",   "+7 000 000-00-03", 21},
            {"Орлова Вера Андреевна",     "ул. Школьная, д. 3",  "+7 000 000-00-04", 20},
            {"Волков Павел Сергеевич",    "ул. Заречная, д. 17", "+7 000 000-00-05", 22}
        };
    ofstream outFile;
    outFile.open("info.txt");
    for(int i = 0; i < n; ++i)
        {   
            outFile << "Номер " << i + 1 << endl;
            outFile << M[i].Name << endl;
            outFile << M[i].add << endl;
            outFile << M[i].phone << endl;
            outFile << M[i].age << endl;
        }
    outFile.close();
    cout << "Введите возраст который хотите удолить ";
    int x;
    cin >> x; 
    ofstream tempFile("temp.txt");
    int num = 0; 
    ifstream inFile("info.txt");
    string number, name, address, phone, age;
    while (getline(inFile, number))
        {   
            getline(inFile, name);
            getline(inFile, address);
            getline(inFile, phone);
            getline(inFile, age);
            if(age == to_string(x))
                {continue;}
            ++num;
            tempFile << "Номер " << num << endl;
            tempFile << name << endl;
            tempFile << address << endl;
            tempFile << phone<< endl;
            tempFile << age << endl;
        }
    inFile.close();
    tempFile.close();
    remove("info.txt");
    rename("temp.txt", "info.txt");
    cout << "Введите номер после которого добавить человека ";
    int z;
    cin >> z;
    string newName, newAddress, newPhone, newAge;
    
    cout << "Введите ФИО: ";
    getline(cin >> ws, newName);
    cout << "Введите адрес: ";
    getline(cin, newAddress);
    cout << "Введите телефон: ";
    getline(cin, newPhone);
    cout << "Введите возраст: ";
    getline(cin, newAge);

    inFile.open("info.txt");
    tempFile.open("temp.txt");
    int position = 0;
    num = 0;
    while(getline(inFile, number))
        {
            getline(inFile, name);
            getline(inFile, address);
            getline(inFile, phone);
            getline(inFile, age);
            ++position;
            ++num;
            tempFile << "Номер " << num << endl;
            tempFile << name << endl;
            tempFile << address << endl;
            tempFile << phone << endl;
            tempFile << age << endl;
            if (position == z)
            {
                ++num;
                tempFile << "Номер " << num << endl;
                tempFile << newName << endl;
                tempFile << newAddress << endl;
                tempFile << newPhone << endl;
                tempFile << newAge << endl;
            }

        }
        tempFile.close();
        inFile.close();
        remove("info.txt");
        rename("temp.txt", "info.txt");
        return 0;
}