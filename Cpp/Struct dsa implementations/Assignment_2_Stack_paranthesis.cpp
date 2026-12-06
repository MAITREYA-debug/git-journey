#include <iostream>
using namespace std;
#define MAX 100
char stack[MAX];
int top = -1;
void push(char ch)
{
    top++;
    stack[top] = ch;
}
char pop()
{
    char ch = stack[top];
    top--;
    return ch;
}
void check(char exp[])
{
    char ch, open;
    for (int i = 0; exp[i] != '\0'; i++)
    {
        ch = exp[i];
        if (ch == '(' || ch == '[' || ch == '{')
            push(ch);
        else if (ch == ')' || ch == ']' || ch == '}')
        {
            if (top == -1)
            {
                cout << "Not balanced";
                return;
            }
            open = pop();
            if ((ch == ')' && open != '(') ||
                (ch == ']' && open != '[') ||
                (ch == '}' && open != '{'))
            {
                cout << "Not balanced";
                return;
            }
        }
    }
    if (top == -1)
        cout << "Balanced";
    else
        cout << "Not balanced";
}
int main()
{
    char exp[MAX + 1];
    cout << "Enter expression: ";
    cin >> exp;
    check(exp);
    cout << endl;
    return 0;
}
