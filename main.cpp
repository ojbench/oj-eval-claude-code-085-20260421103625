#include <iostream>

struct Node {
    int val;
    Node *left;
    Node *right;
    Node(int x) : val(x), left(nullptr), right(nullptr) {}
};

Node* buildTree() {
    int val;
    if (!(std::cin >> val)) return nullptr;
    if (val == -1 || val == -2) return nullptr;

    Node* root = new Node(val);
    root->left = buildTree();
    root->right = buildTree();
    return root;
}

Node* pruneTree(Node* root) {
    if (!root) return nullptr;
    
    root->left = pruneTree(root->left);
    root->right = pruneTree(root->right);
    
    if (root->val == 0 && !root->left && !root->right) {
        delete root;
        return nullptr;
    }
    
    return root;
}

bool isFirst = true;
void printTree(Node* root) {
    if (!isFirst) std::cout << " ";
    isFirst = false;
    
    if (!root) {
        std::cout << "-1";
        return;
    }
    std::cout << root->val;
    printTree(root->left);
    printTree(root->right);
}

void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    Node* root = buildTree();

    root = pruneTree(root);

    printTree(root);
    std::cout << std::endl;

    freeTree(root);

    return 0;
}
