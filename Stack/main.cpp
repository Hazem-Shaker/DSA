#include <bits/stdc++.h>
#include <conio.h>
#include <windows.h>
using namespace std;

class ArrayStack
{
    int* arr;
    int size;
    int tos;

public:
    ArrayStack(int _size = 5)
    {
        size = _size;
        tos = -1;
        arr = new int[size];
    }

    ~ArrayStack()
    {
        delete[] arr;
    }

    bool isEmpty()
    {
        return tos == -1;
    }

    bool isFull()
    {
        return tos == size - 1;
    }

    bool push(int d)
    {
        if (isFull())
            return false;

        arr[++tos] = d;
        return true;
    }

    bool pop(int& d)
    {
        if (isEmpty())
            return false;

        d = arr[tos--];
        return true;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Stack is empty\n";
            return;
        }

        for (int i = tos; i >= 0; i--)
            cout << arr[i] << " ";
        cout << endl;
    }
};

struct node
{
    int d;
    node* prev;
};

class LinkedStack
{
    node* tos;

public:
    LinkedStack()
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

    void display()
    {
        if (isEmpty())
        {
            cout << "Stack is empty\n";
            return;
        }

        node* temp = tos;
        while (temp)
        {
            cout << temp->d << " ";
            temp = temp->prev;
        }
        cout << endl;
    }

    ~LinkedStack()
    {
        int x;
        while (pop(x));
    }
};

int main()
{
    ArrayStack as(5);
    LinkedStack ls;

    int ch, sch, x;

    do
    {
        system("cls");
        cout << "1 Array Based Stack\n";
        cout << "2 Linked List Based Stack\n";
        cout << "3 Exit\n";
        cout << "Choice: ";
        cin >> ch;

        if (ch < 1 || ch > 3)
        {
            cout << "Please choose a valid option\n";
            getch();
            continue;
        }

        if (ch != 3)
        {
            do
            {
                system("cls");
                cout << "1 Push\n";
                cout << "2 Pop\n";
                cout << "3 Display\n";
                cout << "4 Back\n";
                cout << "Choice: ";
                cin >> sch;

                if (sch < 1 || sch > 4)
                {
                    cout << "Please choose a valid option\n";
                    getch();
                    continue;
                }

                if (sch == 1)
                {
                    cout << "Enter value: ";
                    cin >> x;

                    bool ok;
                    if (ch == 1)
                        ok = as.push(x);
                    else
                        ok = ls.push(x);

                    if (!ok)
                        cout << "Stack is full\n";
                    else
                        cout << "Done\n";
                }
                else if (sch == 2)
                {
                    bool ok;
                    if (ch == 1)
                        ok = as.pop(x);
                    else
                        ok = ls.pop(x);

                    if (ok)
                        cout << "Popped: " << x << endl;
                    else
                        cout << "Stack is empty\n";
                }
                else if (sch == 3)
                {
                    if (ch == 1)
                        as.display();
                    else
                        ls.display();
                }

                cout << "\nPress key...";
                getch();

            }
            while (sch != 4);
        }

    }
    while (ch != 3);

    return 0;
}
