#include <iostream>

using namespace std;

struct node
{
    int d;
    node* left;
    node* right;
};

class BST
{
    node* root;

    void insertRecursive(node*& r, node* t)
    {
        if(r==NULL)
            r=t;
        else if(t->d < r->d)
            insertRecursive(r->left,t);
        else
            insertRecursive(r->right,t);
    }

    void insertIterative(node*& r, node* t)
    {
        if(r==NULL)
        {
            r=t;
            return;
        }

        node* current = r;
        node* parent = NULL;

        while(current != NULL)
        {
            parent = current;
            if(t->d < current->d)
                current = current->left;
            else
                current = current->right;
        }

        if(t->d < parent->d)
            parent->left = t;
        else
            parent->right = t;
    }

    node* findMin(node* r)
    {
        while(r->left != NULL)
            r = r->left;
        return r;
    }

    node* deleteNode(node* r, int d)
    {
        if(r == NULL)
            return r;

        if(d < r->d)
            r->left = deleteNode(r->left, d);
        else if(d > r->d)
            r->right = deleteNode(r->right, d);
        else
        {
            if(r->left == NULL)
            {
                node* temp = r->right;
                delete r;
                return temp;
            }
            else if(r->right == NULL)
            {
                node* temp = r->left;
                delete r;
                return temp;
            }

            node* temp = findMin(r->right);
            r->d = temp->d;
            r->right = deleteNode(r->right, temp->d);
        }
        return r;
    }

    void inOrder(node* r)
    {
        if(r==NULL)
            return;
        inOrder(r->left);
        cout << r->d << " ";
        inOrder(r->right);
    }
    void preOrder(node* r)
    {
        if(r==NULL)
            return;
        cout << r->d << " ";

        preOrder(r->left);
        preOrder(r->right);
    }
    void postOrder(node* r)
    {
        if(r==NULL)
            return;

        postOrder(r->left);
        postOrder(r->right);
        cout << r->d << " ";

    }
    node* searchRecursive(node *r,int d)
    {
        if(r==NULL)
            return NULL;
        else if(d==r->d)
            return r;
        else if(d<r->d)
            return searchRecursive(r->left,d);
        else
            return searchRecursive(r->right,d);
    }

    node* findParentNode(node* r, int d)
    {
        if(r==NULL || r->d==d)
            return NULL;

        if((r->left != NULL && r->left->d == d) || (r->right != NULL && r->right->d == d))
            return r;

        if(d < r->d)
            return findParentNode(r->left, d);
        else
            return findParentNode(r->right, d);
    }

public:
    BST()
    {
        root=NULL;
    }

    void appendRecursive(int d)
    {
        node* temp = new node;
        temp->d=d;
        temp->left=temp->right=NULL;
        insertRecursive(root,temp);
    }

    void appendIterative(int d)
    {
        node* temp = new node;
        temp->d=d;
        temp->left=temp->right=NULL;
        insertIterative(root,temp);
    }

    void display()
    {
        inOrder(root);
    }

    int search(int d)
    {
        if(searchRecursive(root, d)==NULL)
            return -1;
        else
            return 1;
    }

    int findParent(int d)
    {
        node* parent = findParentNode(root, d);
        if(parent == NULL)
            return -1;
        else
            return parent->d;
    }

    void remove(int d)
    {
        root = deleteNode(root, d);
    }

};

int main()
{
    BST t1;

    t1.appendRecursive(10);
    t1.appendRecursive(5);
    t1.appendRecursive(20);
    t1.appendRecursive(3);
    t1.appendRecursive(7);
    t1.appendRecursive(15);
    t1.appendRecursive(25);

    cout<<"tree: ";
    t1.display();
    cout<<endl;

    cout<<"search 5: "<<t1.search(5)<<endl;
    cout<<"parent of 7: "<<t1.findParent(7)<<endl;

    t1.remove(5);
    cout<<"after delete 5: ";
    t1.display();
    cout<<endl;

    t1.remove(20);
    cout<<"after delete 20: ";
    t1.display();
    cout<<endl;

    BST t2;
    t2.appendIterative(50);
    t2.appendIterative(30);
    t2.appendIterative(70);
    t2.appendIterative(20);
    t2.appendIterative(40);

    cout<<"tree2: ";
    t2.display();
    cout<<endl;

    t2.remove(30);
    cout<<"after removing 30: ";
    t2.display();

    return 0;
}
