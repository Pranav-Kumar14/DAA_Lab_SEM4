#include <stdio.h>
#include <stdlib.h>

// Define structure for a BST node
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Function to create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Function to insert a node into the BST
struct Node* insert(struct Node* root, int value) {
    if (root == NULL) return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

// Function to find the minimum value node in a subtree (used for deletion)
struct Node* findMin(struct Node* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

// Function to delete a node from the BST
struct Node* deleteNode(struct Node* root, int key) {
    if (root == NULL) return root;

    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else {
        // Case 1: No child
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }
        // Case 2: One child (left or right)
        else if (root->left == NULL) {
            struct Node* temp = root->right;
            free(root);
            return temp;
        } 
        else if (root->right == NULL) {
            struct Node* temp = root->left;
            free(root);
            return temp;
        }
        // Case 3: Two children
        struct Node* temp = findMin(root->right);  // Get inorder successor
        root->data = temp->data;  // Copy inorder successor's value
        root->right = deleteNode(root->right, temp->data);  // Delete successor
    }
    return root;
}

// In-order traversal (Left, Root, Right)
void inOrder(struct Node* root) {
    if (root != NULL) {
        inOrder(root->left);
        printf("%d ", root->data);
        inOrder(root->right);
    }
}

// Pre-order traversal (Root, Left, Right)
void preOrder(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preOrder(root->left);
        preOrder(root->right);
    }
}

// Post-order traversal (Left, Right, Root)
void postOrder(struct Node* root) {
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        printf("%d ", root->data);
    }
}

// Function to calculate the height of the BST
int height(struct Node* root) {
    if (root == NULL)
        return 0; // Height of an empty tree is -1
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

// Function to find the level of a given node
int findLevel(struct Node* root, int key, int level) {
    if (root == NULL)
        return -1; // Node not found

    if (root->data == key)
        return level;

    int left = findLevel(root->left, key, level + 1);
    if (left != -1) return left; // If found in left subtree, return it

    return findLevel(root->right, key, level + 1); // Otherwise, check right subtree
}

// Function for level order traversal (BFS)
void levelOrder(struct Node* root) {
    if (root == NULL) return;

    // Queue implementation using an array
    struct Node* queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root; // Enqueue root

    while (front < rear) {
        struct Node* current = queue[front++]; // Dequeue node
        printf("%d ", current->data);

        if (current->left != NULL)
            queue[rear++] = current->left; // Enqueue left child
        if (current->right != NULL)
            queue[rear++] = current->right; // Enqueue right child
    }
}

int countNodes(struct Node* root){
    if(root==NULL) return 0;
    else return 1+countNodes(root->left)+countNodes(root->right);
}

struct Node* findCCA(struct Node* root, int n1, int n2) {
    if (root == NULL)
        return NULL;

    // If root's value is greater than both n1 and n2, CCA is in the left subtree
    if (root->data > n1 && root->data > n2)
        return findCCA(root->left, n1, n2);

    // If root's value is less than both n1 and n2, CCA is in the right subtree
    if (root->data < n1 && root->data < n2)
        return findCCA(root->right, n1, n2);

    // If one value is on the left and the other is on the right, root is CCA
    return root;
}

// Main function
int main() {
    struct Node* root = NULL;

    // Insert nodes into BST
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Total Nodes in the tree : %d\n", countNodes(root));

    // Print BST Traversals
    printf("In-order Traversal: ");
    inOrder(root);
    printf("\n");

    printf("Pre-order Traversal: ");
    preOrder(root);
    printf("\n");

    printf("Post-order Traversal: ");
    postOrder(root);
    printf("\n");

    // Level Order Traversal
    printf("Level Order Traversal: ");
    levelOrder(root);
    printf("\n");

    // Calculate and print height of the BST
    printf("Height of the BST: %d\n", height(root));

    // Find and print level of a given node
    int nodeValue = 40;
    int level = findLevel(root, nodeValue, 0);
    if (level != -1)
        printf("Level of node %d: %d\n", nodeValue, level);
    else
        printf("Node %d not found in the BST.\n", nodeValue);

    // Delete a node from the BST
    int deleteValue = 50;
    root = deleteNode(root, deleteValue);
    printf("In-order Traversal after deleting %d: ", deleteValue);
    inOrder(root);
    printf("\n");

    int n1 = 20, n2 = 40;
    struct Node* cca = findCCA(root, n1, n2);
    if (cca != NULL)
        printf("Closest Common Ancestor of %d and %d: %d\n", n1, n2, cca->data);
    else
        printf("No Common Ancestor found for %d and %d.\n", n1, n2);

    return 0;
}
