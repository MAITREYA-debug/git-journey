#include <iostream> 
using namespace std;
#define MAX 100
const int MAX_VALUE = 2147483647;
const int MIN_VALUE = -2147483647 - 1;
int valueStack[MAX];
char operatorStack[MAX];
int valueTop = -1, operatorTop = -1;
int precedence(char op)
{
    if (op == '*' || op == '/')
        return 2;
    if (op == '+' || op == '-')
        return 1;
    return 0;
}
int applyOperator()
{
    char op = operatorStack[operatorTop--];
    int right = valueStack[valueTop--];
    long long left = valueStack[valueTop];
    long long result;
    if (op == '+')
        result = left + right;
    else if (op == '-')
        result = left - right;
    else if (op == '*')
        result = left * right;
    else
    {
        if (right == 0)
        {
            cout << "Division by zero is not allowed" << endl;
            return 0;
        }
        result = left / right;
    }
    if (result < MIN_VALUE || result > MAX_VALUE)
    {
        cout << "Value is out of range" << endl;
        return 0;
    }
    valueStack[valueTop] = result;
    return 1;
}

void evaluate(char exp[])
{
    int needValue = 1;

    for (int i = 0; exp[i] != '\0'; i++)
    {
        char ch = exp[i];
        if (needValue)
        {
            if (ch == '(')
                operatorStack[++operatorTop] = ch;
            else if (ch >= '0' && ch <= '9')
            {
                int number = 0;
                while (exp[i] >= '0' && exp[i] <= '9')
                {
                    int digit = exp[i] - '0';
                    if (number > (MAX_VALUE - digit) / 10)
                    {
                        cout << "Value is out of range" << endl;
                        return;
                    }
                    number = number * 10 + digit;
                    i++;
                }
                i--;
                valueStack[++valueTop] = number;
                needValue = 0;
            }
            else
            {
                cout << "Invalid expression" << endl;
                return;
            }
        }
        else if (ch == ')')
        {
            while (operatorTop != -1 && operatorStack[operatorTop] != '(')
            {
                if (!applyOperator())
                    return;
            }
            if (operatorTop == -1)
            {
                cout << "Invalid expression" << endl;
                return;
            }
            operatorTop--;
        }
        else if (precedence(ch) > 0)
        {
            while (operatorTop != -1 && precedence(operatorStack[operatorTop]) >= precedence(ch))
            {
                if (!applyOperator())
                    return;
            }
            operatorStack[++operatorTop] = ch;
            needValue = 1;
        }

        else
        {
            cout << "Invalid expression" << endl;
            return;
        }
    }
    if (needValue)
    {
        cout << "Invalid expression" << endl;
        return;
    }
    while (operatorTop != -1)
    {
        if (operatorStack[operatorTop] == '(')
        {
            cout << "Invalid expression" << endl;
            return;
        }
        if (!applyOperator())
            return;
    }
    cout << "Result = " << valueStack[valueTop] << endl;
}
int main()
{
    char exp[MAX + 2];
    cout << "Enter an expression: ";
    cin.width(MAX + 2);
    if (!(cin >> exp))
        return 0;
    int length = 0;
    while (exp[length] != '\0')
        length++;
    if (length > MAX)
        cout << "Expression is too long" << endl;
    else
        evaluate(exp);
    return 0;
}
