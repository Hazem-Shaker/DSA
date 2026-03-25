#include <bits/stdc++.h>
#include <conio.h>
#include <windows.h>
using namespace std;

void gotoxy(int x, int y)
{
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void textattr(int i)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), i);
}

struct emp
{
    int id;
    char name[30];
    int age;
};

struct node
{
    emp e;
    node* prev;
    node* next;
};

class DLL
{
    node* head;
    node* tail;

    node* searchByID(int id)
    {
        node* temp = head;
        while (temp)
        {
            if (temp->e.id == id)
                return temp;
            temp = temp->next;
        }
        return NULL;
    }

    node* searchByName(char name[])
    {
        node* temp = head;
        while (temp)
        {
            if (strcmp(temp->e.name, name) == 0)
                return temp;
            temp = temp->next;
        }
        return NULL;
    }


public:
    DLL()
    {
        head = tail = NULL;
    }

    void append(int id, char name[], int age)
    {
        if (searchByID(id) != NULL)
        {
            cout << "id exists\n";
            return;
        }

        node* temp = new node();

        temp->e.id = id;
        strcpy(temp->e.name, name);
        temp->e.age = age;

        temp->next = NULL;
        temp->prev = NULL;

        if (head == NULL)
            head = tail = temp;
        else
        {
            temp->prev = tail;
            tail->next = temp;
            tail = temp;
        }
    }


    void display()
    {
        node* temp = head;
        while (temp)
        {
            cout << temp->e.id << " "
                 << temp->e.name << " "
                 << temp->e.age << endl;
            temp = temp->next;
        }
    }


    int count()
    {
        int c = 0;
        node* temp = head;
        while (temp)
        {
            c++;
            temp = temp->next;
        }
        return c;
    }

    emp searchByIDP(int id)
    {
        node* e1 = searchByID(id);
        if (e1 != NULL)
            return e1->e;

        emp e;
        e.id = -1;
        return e;
    }

    emp searchByNameP(char name[])
    {
        node* e1 = searchByName(name);
        if (e1 != NULL)
            return e1->e;

        emp e;
        e.id = -1;
        return e;
    }



    void deleteByID(int id)
    {
        node* temp = searchByID(id);
        if (temp == NULL)
            return;

        if (head == tail)
        {
            delete temp;
            head = tail = NULL;
        }
        else if (head == temp)
        {
            head = head->next;
            head->prev = NULL;
            delete temp;
        }
        else if (tail == temp)
        {
            tail = tail->prev;
            tail->next = NULL;
            delete temp;
        }
        else
        {
            temp->prev->next = temp->next;
            temp->next->prev = temp->prev;
            delete temp;
        }
    }

    void deleteByName(char name[])
    {
        node* temp = searchByName(name);
        if (temp == NULL)
            return;

        if (head == tail)
        {
            delete temp;
            head = tail = NULL;
        }
        else if (head == temp)
        {
            head = head->next;
            head->prev = NULL;
            delete temp;
        }
        else if (tail == temp)
        {
            tail = tail->prev;
            tail->next = NULL;
            delete temp;
        }
        else
        {
            temp->prev->next = temp->next;
            temp->next->prev = temp->prev;
            delete temp;
        }
    }

    void deleteAll()
    {
        node* temp = head;
        while (temp)
        {
            node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
        head = tail = NULL;
    }



    ~DLL()
    {
        node* temp = head;
        while (temp)
        {
            node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }
};

int main()
{
    DLL d;
    int ch, sch;

    do
    {
        system("cls");
        cout << "1 New\n";
        cout << "2 Display\n";
        cout << "3 Count\n";
        cout << "4 Search\n";
        cout << "5 Delete\n";
        cout << "6 Delete All\n";
        cout << "7 Exit\n";
        cout << "Choice: ";
        cin >> ch;

        system("cls");

        if (ch == 1)
        {
            emp e;
            cout << "id: ";
            cin >> e.id;
            cout << "name: ";
            cin >> e.name;
            cout << "age: ";
            cin >> e.age;

            d.append(e.id, e.name, e.age);
            cout << "added\n";
        }
        else if (ch == 2)
        {
            d.display();
        }
        else if (ch == 3)
        {
            cout << d.count() << endl;
        }
        else if (ch == 4)
        {
            cout << "1 by id\n";
            cout << "2 by name\n";
            cout << "choice: ";
            cin >> sch;

            if (sch != 1 && sch != 2)
            {
                cout << "wrong choice\n";
            }
            else if (sch == 1)
            {
                cout << "enter id: ";
                int id;
                cin >> id;
                emp e = d.searchByIDP(id);
                if (e.id == -1)
                    cout << "not found\n";
                else
                    cout << e.id << " " << e.name << " " << e.age << endl;
            }
            else
            {
                cout << "enter name: ";
                char name[30];
                cin >> name;
                emp e = d.searchByNameP(name);
                if (e.id == -1)
                    cout << "not found\n";
                else
                    cout << e.id << " " << e.name << " " << e.age << endl;
            }
        }

        else if (ch == 5)
        {
            cout << "1 by id\n";
            cout << "2 by name\n";
            cout << "choice: ";
            cin >> sch;

            if (sch != 1 && sch != 2)
            {
                cout << "wrong choice\n";
            }
            else if (sch == 1)
            {
                cout << "enter id: ";
                int id;
                cin >> id;
                d.deleteByID(id);
                cout << "done\n";
            }
            else
            {
                cout << "enter name: ";
                char name[30];
                cin >> name;
                d.deleteByName(name);
                cout << "done\n";
            }
        }

        else if (ch == 6)
        {
            d.deleteAll();
            cout << "all deleted\n";
        }

        cout << "\npress key...";
        getch();

    }
    while (ch != 7);

    return 0;
}
