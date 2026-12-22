#include <iostream>
#include <string>

using namespace std;

struct Node
{
    char key;
    Node* next;
};

void push(Node*& top, char val)
{
    Node* p = new Node{};
    p->key = val;
    p->next = top;
    top = p;
}

bool pop(Node*& top, char& val)
{
    if (top == nullptr)
        return false;

    Node* temp = top;
    val = temp->key;
    top = top->next;
    delete temp;
    return true;
}

void deleteStack(Node*& top)
{
    char x = 0;
    while (pop(top, x))
    {
    }
}

int main()
{
    string s;
    getline(cin, s);

    Node* top = nullptr;
    bool ok = true;

    for (char c : s)
    {
        if (c == '(' || c == '[' || c == '{')
        {
            push(top, c);
        }
        else
        {
            char p = 0;
            if (!pop(top, p))
            {
                ok = false;
                break;
            }

            if (!((p == '(' && c == ')') ||
                  (p == '[' && c == ']') ||
                  (p == '{' && c == '}')))
            {
                ok = false;
                break;
            }
        }
    }

    if (ok && top == nullptr)
        cout << "YES\n";
    else
        cout << "NO\n";

    deleteStack(top);
    return 0;
}
