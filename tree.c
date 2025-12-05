 #include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for a binary tree node
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Function to create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function to insert a node at a specific location using a direction array
void insert(struct Node* root, int value, char direction[]) {
    if (root == NULL) {
        printf("Tree is empty!\n");
        return;
    }

    struct Node* current = root;
    int len = strlen(direction);

    // Traverse the tree following the direction array
    for (int i = 0; i < len - 1; i++) {
        if (direction[i] == 'L') {
            if (current->left == NULL) {
                printf("Invalid path: No node exists at %.*s\n", i + 1, direction);
                return;
            }
            current = current->left;
        } else if (direction[i] == 'R') {
            if (current->right == NULL) {
                printf("Invalid path: No node exists at %.*s\n", i + 1, direction);
                return;
            }
            current = current->right;
        } else {
            printf("Invalid character in direction array! Use only 'L' or 'R'.\n");
            return;
        }
    }

    // Insert at the final position
    if (direction[len - 1] == 'L') {
        if (current->left == NULL)
            current->left = createNode(value);
        else
            printf("Insertion failed: Left child already exists at %s\n", direction);
    } else if (direction[len - 1] == 'R') {
        if (current->right == NULL)
            current->right = createNode(value);
        else
            printf("Insertion failed: Right child already exists at %s\n", direction);
    } else {
        printf("Invalid character in direction array! Use only 'L' or 'R'.\n");
    }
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

// Function to calculate the height of the tree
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
    if (left != -1) return left;

    return findLevel(root->right, key, level + 1);
}

int countNodes(struct Node* root){
    if(root==NULL) return 0;
    else return 1+countNodes(root->left)+countNodes(root->right);
}

// Function for level order traversal (BFS)
void levelOrder(struct Node* root) {
    if (root == NULL) return;

    struct Node* queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        struct Node* current = queue[front++];
        printf("%d ", current->data);

        if (current->left != NULL)
            queue[rear++] = current->left;
        if (current->right != NULL)
            queue[rear++] = current->right;
    }
}

// Function to delete a node and its subtree
struct Node* deleteTree(struct Node* root, int key) {
    if (root == NULL) return NULL;

    if (root->data == key) {
        free(root);
        return NULL;
    }

    root->left = deleteTree(root->left, key);
    root->right = deleteTree(root->right, key);
    return root;
}

struct Node* findCCA(struct Node* root, int n1, int n2) {
    if (root == NULL)
        return NULL;

    // If root matches either of the nodes, it is the CCA
    if (root->data == n1 || root->data == n2)
        return root;

    // Recur for left and right subtrees
    struct Node* leftCCA = findCCA(root->left, n1, n2);
    struct Node* rightCCA = findCCA(root->right, n1, n2);

    // If both left and right subtrees return non-null, root is the CCA
    if (leftCCA != NULL && rightCCA != NULL)
        return root;

    // Otherwise, return the non-null subtree result
    return (leftCCA != NULL) ? leftCCA : rightCCA;
}

// Main function
int main() {
    struct Node* root = createNode(1); // Creating root node

    // Manually adding a basic structure
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);

    printf("Total Nodes in the tree : %d\n", countNodes(root));

    printf("Initial In-order Traversal: ");
    inOrder(root);
    printf("\n");

    // Inserting nodes using direction arrays
    insert(root, 10, "LRL"); // Insert 10 at left -> right -> left
    insert(root, 20, "RRL"); // Insert 20 at right -> right -> left
    insert(root, 30, "LL");  // Insert 30 at left -> left
    insert(root, 40, "RRR"); // Insert 40 at right -> right -> right (invalid)

    printf("\nUpdated In-order Traversal: ");
    inOrder(root);
    printf("\n");

    // Pre-order Traversal
    printf("Pre-order Traversal: ");
    preOrder(root);
    printf("\n");

    // Post-order Traversal
    printf("Post-order Traversal: ");
    postOrder(root);
    printf("\n");

    // Level Order Traversal
    printf("Level Order Traversal: ");
    levelOrder(root);
    printf("\n");

    // Calculate and print height of the tree
    printf("Height of the tree: %d\n", height(root));

    // Find and print level of a given node
    int nodeValue = 5;
    int level = findLevel(root, nodeValue, 0);
    if (level != -1)
        printf("Level of node %d: %d\n", nodeValue, level);
    else
        printf("Node %d not found in the tree.\n", nodeValue);

    // Deleting a subtree
    int deleteValue = 2;
    root = deleteTree(root, deleteValue);
    printf("In-order Traversal after deleting %d: ", deleteValue);
    inOrder(root);
    printf("\n");

    int node1 = 4, node2 = 5;
    struct Node* cca = findCCA(root, node1, node2);
    if (cca != NULL)
        printf("Closest Common Ancestor of %d and %d: %d\n", node1, node2, cca->data);
    else
        printf("No common ancestor found for %d and %d\n", node1, node2);

    return 0;
}
