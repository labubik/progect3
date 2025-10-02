#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* left;
    Node* right;

    Node(int v) {
        value = v;
        left =nullptr;
        right = nullptr;
    }

};

Node* createTree() {
    int value;
    cin >> value;
    if (value == 0) return nullptr;

    Node* root = new Node(value);
    root->left = createTree();
    root->right = createTree();
    return root;
}

// left -> root -> right
void inorderTraversal(Node* root) {
    if (root == nullptr) return;
    inorderTraversal(root->left);
    cout << root->value << " ";
    inorderTraversal(root->right);
}

//  left -> right -> root
void reverseOrderTraversal(Node* root) {
    if (root == nullptr) return;
    reverseOrderTraversal(root->left);
    reverseOrderTraversal(root->right);
    cout << root->value << " ";
}



bool isMirror(Node* t1, Node* t2) {
    if (t1 == nullptr && t2 == nullptr) return true;
    if (t1 == nullptr || t2 == nullptr) return false;
    return (t1->value == t2->value &&
            isMirror(t1->left, t2->right) &&
            isMirror(t1->right, t2->left));
}

bool isSymmetric(Node* root) {
    if (root == nullptr) return true;
    return isMirror(root->left, root->right);
}


int treeHeight (Node* root) {
    if (!root) return 0;
    int left_deep = treeHeight(root->left);
    int right_deep = treeHeight(root->right);

    return 1+ max(left_deep, right_deep);
}

int findMax(Node* root) {
    if (root == nullptr) return 0;

    int leftmax = findMax(root->left);
    int rightmax = findMax(root->right);
    return max(root->value, max(leftmax, rightmax));
}


int main() {
    cout << "enter value of node:\n";
    Node* root = createTree();

    cout << "\nInorder (Left -> Root -> Right): ";
    inorderTraversal(root);

    cout << "\nReverse Order (Left -> Right -> Root): ";
    reverseOrderTraversal(root);

    cout << "\n\nIs Symmetric? " << (isSymmetric(root) ? "Yes" : "No") << endl;
    cout << "Tree Height: " << treeHeight(root) << endl;
    cout << "Max Element: " << findMax(root) << endl;

    return 0;
}