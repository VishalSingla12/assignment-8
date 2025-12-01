#include <iostream>
#include <climits>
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

bool isBSTUtil(Node* root, int minVal, int maxVal) {
    if (root == NULL) return true;
    
    if (root->data < minVal || root->data > maxVal)
        return false;
    
    return isBSTUtil(root->left, minVal, root->data - 1) &&
           isBSTUtil(root->right, root->data + 1, maxVal);
}

bool isBST(Node* root) {
    return isBSTUtil(root, INT_MIN, INT_MAX);
}

int main() {
    Node* root1 = createNode(4);
    root1->left = createNode(2);
    root1->right = createNode(5);
    root1->left->left = createNode(1);
    root1->left->right = createNode(3);
    
    if (isBST(root1))
        cout << "Tree 1 is a BST" << endl;
    else
        cout << "Tree 1 is not a BST" << endl;
    
    Node* root2 = createNode(3);
    root2->left = createNode(2);
    root2->right = createNode(5);
    root2->left->left = createNode(1);
    root2->left->right = createNode(4);
    
    if (isBST(root2))
        cout << "Tree 2 is a BST" << endl;
    else
        cout << "Tree 2 is not a BST" << endl;
    
    return 0;
}