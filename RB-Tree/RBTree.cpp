#include <iostream>
#include <string>

using namespace std;

struct Node {
    int data;
    string color;
    Node *left, *right, *parent;

    Node(int data) {
        this->data = data;
        this->color = "RED";
        left = right = parent = nullptr;
    }
};

class RedBlackTree {
private:
    Node* root;
    Node* NIL;

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;

        if (y->left != NIL) y->left->parent = x;
        y->parent = x->parent;

        if (x->parent == nullptr)      root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else                          x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* x) {
        Node* y = x->left;
        x->left = y->right;

        if (y->right != NIL) y->right->parent = x;
        y->parent = x->parent;

        if (x->parent == nullptr)       root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else                           x->parent->left = y;

        y->right = x;
        x->parent = y;
    }


    void fixInsert(Node* k) {
        while (k != root && k->parent->color == "RED") {
            if (k->parent == k->parent->parent->left) {
                Node* uncle = k->parent->parent->right;

                if (uncle->color == "RED") {            
                    k->parent->color = "BLACK";
                    uncle->color = "BLACK";
                    k->parent->parent->color = "RED";
                    k = k->parent->parent;
                } else {
                    if (k == k->parent->right) {       
                        k = k->parent;
                        leftRotate(k);
                    }
                    k->parent->color = "BLACK";        
                    k->parent->parent->color = "RED";
                    rightRotate(k->parent->parent);
                }
            } else {                                   
                Node* uncle = k->parent->parent->left;

                if (uncle->color == "RED") {
                    k->parent->color = "BLACK";
                    uncle->color = "BLACK";
                    k->parent->parent->color = "RED";
                    k = k->parent->parent;
                } else {
                    if (k == k->parent->left) {
                        k = k->parent;
                        rightRotate(k);
                    }
                    k->parent->color = "BLACK";
                    k->parent->parent->color = "RED";
                    leftRotate(k->parent->parent);
                }
            }
        }
        root->color = "BLACK";
    }

public:
    RedBlackTree() {
        NIL = new Node(0);
        NIL->color = "BLACK";
        NIL->left = NIL->right = NIL;
        root = NIL;
    }

    void insert(int data) {
        Node* node = new Node(data);
        node->left = node->right = NIL;

        Node* parent = nullptr;
        Node* current = root;

        while (current != NIL) {
            parent = current;
            if (node->data < current->data) current = current->left;
            else current = current->right;
        }

        node->parent = parent;

        if (parent == nullptr)      root = node;
        else if (node->data < parent->data) parent->left = node;
        else                               parent->right = node;

        // Step 2: Handle edge cases and fix RB properties
        if (node->parent == nullptr) {
            node->color = "BLACK";
            return;
        }
        if (node->parent->parent == nullptr) return;

        fixInsert(node);
    }

    void inorder(Node* node) {
        if (node != NIL) {
            inorder(node->left);
            cout << node->data << "(" << node->color << ") ";
            inorder(node->right);
        }
    }

    Node* getRoot() { return root; }
};

int main() {
    RedBlackTree rbt;
    rbt.insert(10);
    rbt.insert(20);
    rbt.insert(30);
    rbt.insert(15);

    cout << "Inorder Traversal -> ";
    rbt.inorder(rbt.getRoot());
    cout << endl;

    return 0;
}