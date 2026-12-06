#include <iostream> 
using namespace std;
#define MAX 100
char stack[MAX];
int top = -1, pushes = 0, pops = 0, peak = 0;
void push(char value)
{
    if (top == MAX - 1)
        return;
    top++;
    stack[top] = value;
    pushes++;
    if (top + 1 > peak)
        peak = top + 1;
}
char pop()
{
    if (top == -1)
        return '\0';
    char value = stack[top];
    top--;
    pops++;
    return value;
}
int main()
{
    char text[MAX + 1];
    int choice;
    cout << "String Reversal Using a Stack\n"
            "1. Reverse a string\n"
            "2. Exit\n";
    while (1)
    {
        cout << "Enter your choice: ";
        cin >> choice;
        if (choice == 2)
            break;
        if (choice != 1)
            continue;
        top = -1;
        pushes = pops = peak = 0;
        cout << "Enter a string: ";
        cin >> text;
        for (int i = 0; text[i] != '\0'; i++)
            push(text[i]);
        cout << "Reversed string: ";

        while (top != -1)
            cout << pop();
        cout << endl;
        cout << "Pushes: " << pushes << ", Pops: " << pops << ", Peak size: " << peak << endl;
    }
    return 0;
}
