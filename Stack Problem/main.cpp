#include <iostream>
#include <string.h>
#include <iostream>
#include <string.h>

using namespace std;

struct node
{
    int d;
    node* prev;
};

class Stack
{
    node* tos;

public:
    Stack()
    {
        tos = NULL;
    }

    bool isEmpty()
    {
        return tos == NULL;
    }

    bool push(int d)
    {
        node* temp = new node();
        temp->d = d;
        temp->prev = tos;
        tos = temp;
        return true;
    }

    bool pop(int& d)
    {
        if (isEmpty())
            return false;

        d = tos->d;
        node* temp = tos;
        tos = tos->prev;
        delete temp;
        return true;
    }

    int peek()
    {
        if (!isEmpty())
            return tos->d;
        return -1;
    }

    ~Stack()
    {
        int x;
        while (pop(x));
    }
};

int prec(char op)
{
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

int apply(int a, int b, char op)
{
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '/')
    {
        if (b == 0)
        {
            cout << "Error: Division by zero!" << endl;
            return 0;
        }
        return a / b;
    }
    return 0;
}

void solveTop(Stack &operands, Stack &operators)
{
    int b, a, o;
    operands.pop(b);
    operands.pop(a);
    operators.pop(o);
    operands.push(apply(a, b, (char)o));
}

int isDigit(char c)
{
    return (c >= '0' && c <= '9');
}

bool isOperator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int main()
{
    char exp[200];
    cout << "Enter equation: ";
    cin >> exp;

    Stack operands;
    Stack operators;

    for (int i = 0; i < strlen(exp); i++)
    {
        char c = exp[i];
        if (c == ' ') continue;

        if (c == '(')
        {
            operators.push(c);
        }
        else if (c == ')')
        {
            while (!operators.isEmpty() && operators.peek() != '(')
                solveTop(operands, operators);
            int temp;
            operators.pop(temp); // remove '('
        }
        else if (isDigit(c) || (c == '-' && (i == 0 || exp[i-1] == '(')))
        {
            int sign = 1;
            if (c == '-')
            {
                sign = -1;
                i++;
            }

            int number = 0;
            while (i < strlen(exp) && isDigit(exp[i]))
            {
                number = number * 10 + (exp[i] - '0');
                i++;
            }
            i--;

            operands.push(number * sign);
        }
        else
        {
            if (!isOperator(c))
            {
                cout << "Invalid operator" << endl;
                return 0;
            }

            while (!operators.isEmpty() && prec((char)operators.peek()) >= prec(c))
                solveTop(operands, operators);

            operators.push(c);
        }
    }

    while (!operators.isEmpty())
    {
        solveTop(operands, operators);
    }

    int result;
    operands.pop(result);
    cout << "Result = " << result << endl;

    return 0;
}

//((-6*4)+50)/16*4-6*7-90/10    -> -47
//((15/(7-(1+1)))*3)-(2+(1+1))  -> 5
//(((-5+3)*4)+100)/(-3+5)       -> 46


//Key changes are
//Stack operands;
//Stack operators;
//instead of
//Stack operands(300);
//Stack operators(300);

