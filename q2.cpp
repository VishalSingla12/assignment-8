#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, int data) {
    if (root == NULL) return createNode(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    return root;
}

Node* searchRecursive(Node* root, int key) {
    if (root == NULL || root->data == key)
        return root;
    if (key < root->data)
        return searchRecursive(root->left, key);
    return searchRecursive(root->right, key);
}

Node* searchNonRecursive(Node* root, int key) {
    while (root != NULL && root->data != key) {
        if (key < root->data)
            root = root->left;
        else
            root = root->right;
    }
    return root;
}

Node* findMax(Node* root) {
    if (root == NULL) return NULL;
    while (root->right != NULL)
        root = root->right;
    return root;
}

Node* findMin(Node* root) {
    if (root == NULL) return NULL;
    while (root->left != NULL)
        root = root->left;
    return root;
}

Node* findSuccessor(Node* root, int key) {
    Node* current = searchNonRecursive(root, key);
    if (current == NULL) return NULL;
    
    if (current->right != NULL)
        return findMin(current->right);
    
    Node* successor = NULL;
    Node* ancestor = root;
    while (ancestor != current) {
        if (current->data < ancestor->data) {
            successor = ancestor;
            ancestor = ancestor->left;
        } else {
            ancestor = ancestor->right;
        }
    }
    return successor;
}

Node* findPredecessor(Node* root, int key) {
    Node* current = searchNonRecursive(root, key);
    if (current == NULL) return NULL;
    
    if (current->left != NULL)
        return findMax(current->left);
    
    Node* predecessor = NULL;
    Node* ancestor = root;
    while (ancestor != current) {
        if (current->data > ancestor->data) {
            predecessor = ancestor;
            ancestor = ancestor->right;
        } else {
            ancestor = ancestor->left;
        }
    }
    return predecessor;
}

int main() {
    Node* root = NULL;
    root = insert(root, 50);
    insert(root, 30);
    insert(root, 70);
    insert(root, 20);
    insert(root, 40);
    insert(root, 60);
    insert(root, 80);
    
    Node* found = searchRecursive(root, 40);
    cout << "Search Recursive (40): " << (found ? "Found" : "Not Found") << endl;
    
    found = searchNonRecursive(root, 40);
    cout << "Search Non-Recursive (40): " << (found ? "Found" : "Not Found") << endl;
    
    Node* maxNode = findMax(root);
    cout << "Maximum: " << (maxNode ? maxNode->data : -1) << endl;
    
    Node* minNode = findMin(root);
    cout << "Minimum: " << (minNode ? minNode->data : -1) << endl;
    
    Node* succ = findSuccessor(root, 40);
    cout << "Successor of 40: " << (succ ? succ->data : -1) << endl;
    
    Node* pred = findPredecessor(root, 40);
    cout << "Predecessor of 40: " << (pred ? pred->data : -1) << endl;
    
    return 0;
}