#include <bits/stdc++.h>
#include <conio.h>
#include <windows.h>
using namespace std;

class ArrayQueue
{
    int front, rear, size;
    int* arr;

public:
    ArrayQueue(int s)
    {
        size = s;
        arr = new int[size];
        front = rear = -1;
    }

    ~ArrayQueue()
    {
        delete[] arr;
    }

    bool isEmpty()
    {
        return front == -1;
    }

    bool isFull()
    {
        return rear == size - 1;
    }

    bool enqueue(int x)
    {
        if (isFull())
            return false;

        if (isEmpty())
            front = 0;

        arr[++rear] = x;
        return true;
    }

    bool dequeue(int& x)
    {
        if (isEmpty())
            return false;

        x = arr[front++];

        if (front > rear)
            front = rear = -1;

        return true;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return;
        }

        for (int i = front; i <= rear; i++)
            cout << arr[i] << " ";
        cout << endl;
    }
};

class CircularQueue
{
    int front, rear, size;
    int* arr;

public:
    CircularQueue(int s)
    {
        size = s;
        arr = new int[size];
        front = rear = -1;
    }

    ~CircularQueue()
    {
        delete[] arr;
    }

    bool isEmpty()
    {
        return front == -1;
    }

    bool isFull()
    {
        return (front == (rear + 1) % size);
    }

    bool enqueue(int x)
    {
        if (isFull())
            return false;

        if (isEmpty())
            front = rear = 0;
        else
            rear = (rear + 1) % size;

        arr[rear] = x;
        return true;
    }

    bool dequeue(int& x)
    {
        if (isEmpty())
            return false;

        x = arr[front];

        if (front == rear)
            front = rear = -1;
        else
            front = (front + 1) % size;

        return true;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return;
        }

        int i = front;
        while (true)
        {
            cout << arr[i] << " ";
            if (i == rear)
                break;
            i = (i + 1) % size;
        }
        cout << endl;
    }
};

struct node
{
    int data;
    node* next;
};

class LinkedQueue
{
    node* front;
    node* rear;

public:
    LinkedQueue()
    {
        front = rear = NULL;
    }

    bool isEmpty()
    {
        return front == NULL;
    }

    void enqueue(int x)
    {
        node* temp = new node();
        temp->data = x;
        temp->next = NULL;

        if (isEmpty())
            front = rear = temp;
        else
        {
            rear->next = temp;
            rear = temp;
        }
    }

    bool dequeue(int& x)
    {
        if (isEmpty())
            return false;

        node* temp = front;
        x = front->data;
        front = front->next;

        if (!front)
            rear = NULL;

        delete temp;
        return true;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return;
        }

        node* temp = front;
        while (temp)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    ~LinkedQueue()
    {
        int x;
        while (dequeue(x));
    }
};

int main()
{
    ArrayQueue aq(5);
    CircularQueue cq(5);
    LinkedQueue lq;

    int ch, sch, x;

    do
    {
        system("cls");
        cout << "1 Array Queue (Linear)\n";
        cout << "2 Array Queue (Circular)\n";
        cout << "3 Linked List Queue\n";
        cout << "4 Exit\n";
        cout << "Choice: ";
        cin >> ch;

        if (ch < 1 || ch > 4)
        {
            cout << "Please choose a valid option\n";
            getch();
            continue;
        }

        if (ch != 4)
        {
            do
            {
                system("cls");
                cout << "1 Enqueue\n";
                cout << "2 Dequeue\n";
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

                    bool ok = true;
                    if (ch == 1) ok = aq.enqueue(x);
                    else if (ch == 2) ok = cq.enqueue(x);
                    else lq.enqueue(x);

                    if (!ok)
                        cout << "Queue is full\n";
                    else
                        cout << "Done\n";
                }
                else if (sch == 2)
                {
                    bool ok = false;
                    if (ch == 1) ok = aq.dequeue(x);
                    else if (ch == 2) ok = cq.dequeue(x);
                    else ok = lq.dequeue(x);

                    if (ok)
                        cout << "Dequeued: " << x << endl;
                    else
                        cout << "Queue is empty\n";
                }
                else if (sch == 3)
                {
                    if (ch == 1) aq.display();
                    else if (ch == 2) cq.display();
                    else lq.display();
                }

                cout << "\nPress key...";
                getch();

            } while (sch != 4);
        }

    } while (ch != 4);

    return 0;
}
