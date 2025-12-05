#include <stdio.h>
#include <stdlib.h>

// Structure for AVL tree node
typedef struct Node {
    int key;
    struct Node *left, *right;
    int height;
} Node;

int rotationCount = 0; // Global counter for rotations

// Function to get the height of a node
int height(Node *N) {
    return (N == NULL) ? 0 : N->height;
}

// Function to get maximum of two integers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Create a new node
Node* createNode(int key) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->key = key;
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

// Right rotate subtree rooted with y
Node* rightRotate(Node* y) {
    rotationCount++;
    printf("Right Rotation performed on node %d\n", y->key);
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

// Left rotate subtree rooted with x
Node* leftRotate(Node* x) {
    rotationCount++;
    printf("Left Rotation performed on node %d\n", x->key);
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

// Get balance factor of node N
int getBalance(Node* N) {
    return (N == NULL) ? 0 : height(N->left) - height(N->right);
}

// Insert a key into the AVL tree
Node* insert(Node* node, int key) {
    if (node == NULL) return createNode(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    // Left Heavy (Right Rotation)
    if (balance > 1 && key < node->left->key) {
        return rightRotate(node);
    }
    
    // Right Heavy (Left Rotation)
    if (balance < -1 && key > node->right->key) {
        return leftRotate(node);
    }
    
    // Left-Right Case (Left Rotate + Right Rotate)
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    
    // Right-Left Case (Right Rotate + Left Rotate)
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Inorder traversal
void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}

// Function to find the node with the minimum value in a tree
Node* findMin(Node* node) {
    while (node && node->left != NULL)
        node = node->left;
    return node;
}

// Function to find the node with the maximum value in a tree
Node* findMax(Node* node) {
    while (node && node->right != NULL)
        node = node->right;
    return node;
}

// Function to find predecessor and successor
void findPreSuc(Node* root, Node** pre, Node** suc, int key) {
    if (root == NULL) return;

    if (root->key == key) {
        // Predecessor is the rightmost child of left subtree
        if (root->left)
            *pre = findMax(root->left);

        // Successor is the leftmost child of right subtree
        if (root->right)
            *suc = findMin(root->right);
    } 
    else if (key < root->key) {
        *suc = root;
        findPreSuc(root->left, pre, suc, key);
    } 
    else {
        *pre = root;
        findPreSuc(root->right, pre, suc, key);
    }
}


int main() {
    Node* root = NULL;
    int key;
    
    printf("Enter numbers to insert into AVL tree (enter -1 to stop):\n");
    while (1) {
        scanf("%d", &key);
        if (key == -1) break;
        root = insert(root, key);
        printf("Inserted %d. Current AVL inorder traversal: ", key);
        inorder(root);
        printf("\n");
    }
    
    printf("Final AVL tree inorder traversal: ");
    inorder(root);
    printf("\nTotal rotations: %d\n", rotationCount);

        int target;
    printf("Enter key to find predecessor and successor: ");
    scanf("%d", &target);
    Node *pre = NULL, *suc = NULL;

    findPreSuc(root, &pre, &suc, target);

    if (pre != NULL)
        printf("Inorder Predecessor of %d is %d\n", target, pre->key);
    else
        printf("No Inorder Predecessor for %d\n", target);

    if (suc != NULL)
        printf("Inorder Successor of %d is %d\n", target, suc->key);
    else
        printf("No Inorder Successor for %d\n", target);


    return 0;
}