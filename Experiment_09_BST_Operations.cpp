#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left;
    Node *Right;
};

class BST
{
    Node *root;

public:
    BST() { root = NULL; }

    // ---------- INSERT ----------
    Node* Create(Node *root, int value)
    {
        if (root == NULL)
        {
            Node *newNode = new Node;
            newNode->data = value;
            newNode->left = NULL;
            newNode->Right = NULL;
            return newNode;
        }
        if (value < root->data)
            root->left = Create(root->left, value);
        else if (value > root->data)
            root->Right = Create(root->Right, value);
        return root;
    }

    void insertElement(int value)
    {
        root = Create(root, value);
        cout << "\nElement inserted successfully!";
    }

    // ---------- SEARCH ----------
    bool search(int key)
    {
        Node *temp = root;
        while (temp != NULL)
        {
            if (key == temp->data) return true;
            else if (key < temp->data) temp = temp->left;
            else temp = temp->Right;
        }
        return false;
    }

    // ---------- DELETE ----------
    Node* findMin(Node *r)
    {
        while (r->left != NULL) r = r->left;
        return r;
    }

    Node* Delete(Node *r, int key)
    {
        if (r == NULL) return NULL;          // key not present
        if (key < r->data)
            r->left = Delete(r->left, key);
        else if (key > r->data)
            r->Right = Delete(r->Right, key);
        else
        {
            if (r->left == NULL)             // 0 or 1 child
            {
                Node *t = r->Right;
                delete r;
                return t;
            }
            if (r->Right == NULL)
            {
                Node *t = r->left;
                delete r;
                return t;
            }
            Node *t = findMin(r->Right);     // two children
            r->data = t->data;               // copy in-order successor
            r->Right = Delete(r->Right, t->data);
        }
        return r;
    }

    void deleteElement(int key)
    {
        if (!search(key)) { cout << "\nElement not found, cannot delete!"; return; }
        root = Delete(root, key);
        cout << "\nElement deleted successfully!";
    }

    // ---------- TRAVERSALS ----------
    void Inorder(Node *root)
    {
        if (root == NULL) return;
        Inorder(root->left);
        cout << root->data << " ";
        Inorder(root->Right);
    }

    void Preorder(Node *root)
    {
        if (root == NULL) return;
        cout << root->data << " ";
        Preorder(root->left);
        Preorder(root->Right);
    }

    void Postorder(Node *root)
    {
        if (root == NULL) return;
        Postorder(root->left);
        Postorder(root->Right);
        cout << root->data << " ";
    }

    void display()
    {
        if (root == NULL) { cout << "\nTree is empty!"; return; }
        cout << "\nIn-order   : "; Inorder(root);
        cout << "\nPre-order  : "; Preorder(root);
        cout << "\nPost-order : "; Postorder(root);
    }
};

int main()
{
    BST b;
    int choice, data;

    do
    {
        cout << "\n\n1. Insert Element";
        cout << "\n2. Delete Element";
        cout << "\n3. Search Element";
        cout << "\n4. Display Tree";
        cout << "\n5. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter element to insert: ";
            cin >> data;
            b.insertElement(data);
            break;
        case 2:
            cout << "Enter element to delete: ";
            cin >> data;
            b.deleteElement(data);
            break;
        case 3:
            cout << "Enter element to search: ";
            cin >> data;
            if (b.search(data))
                cout << "\nElement " << data << " FOUND in the tree.";
            else
                cout << "\nElement " << data << " NOT found.";
            break;
        case 4:
            b.display();
            break;
        case 5:
            cout << "\nExiting program...";
            break;
        default:
            cout << "\nInvalid choice!";
        }
    } while (choice != 5);

    return 0;
}
