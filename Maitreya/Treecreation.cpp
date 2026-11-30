#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node *lchild;
    Node *rchild;
};

Node* newNode(int val) {
    Node* temp = new Node;
    temp->data = val;
    temp->lchild = NULL;
    temp->rchild = NULL;
    return temp;
}

Node* addNode(Node* root, int val) {
    if (root == NULL) {
        return newNode(val);
    }
    if (val < root->data) {
        root->lchild = addNode(root->lchild, val);
    } else if (val > root->data) {
        root->rchild = addNode(root->rchild, val);
    }
    return root;
}

// Preorder: Root -> Left -> Right
void showPreorder(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    showPreorder(root->lchild);
    showPreorder(root->rchild);
}

// Inorder: Left -> Root -> Right
void showInorder(Node* root) {
    if (root == NULL) return;
    showInorder(root->lchild);
    cout << root->data << " ";
    showInorder(root->rchild);
}

// Postorder: Left -> Right -> Root
void showPostorder(Node* root) {
    if (root == NULL) return;
    showPostorder(root->lchild);
    showPostorder(root->rchild);
    cout << root->data << " ";
}

// Level Order: Level by level using a queue
void showLevelOrder(Node* root) {
    if (root == NULL) return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        cout << curr->data << " ";

        if (curr->lchild != NULL) q.push(curr->lchild);
        if (curr->rchild != NULL) q.push(curr->rchild);
    }
}

int main() {
    Node* root = NULL;

    root = addNode(root, 50);
    addNode(root, 30);
    addNode(root, 70);
    addNode(root, 20);
    addNode(root, 40);
    addNode(root, 60);
    addNode(root, 80);

    cout << "Preorder:    ";
    showPreorder(root);
    cout << endl;

    cout << "Inorder:     ";
    showInorder(root);
    cout << endl;

    cout << "Postorder:   ";
    showPostorder(root);
    cout << endl;

    cout << "Level Order: ";
    showLevelOrder(root);
    cout << endl;

    return 0;
}
