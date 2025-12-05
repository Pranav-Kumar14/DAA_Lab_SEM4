#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int n;                // number of keys
    int keys[2];          // can hold up to 2 keys
    struct Node *children[3]; // 2 or 3 children
    int isLeaf;
} Node;

// Create a new node
Node* createNode(int key, Node* left, Node* right) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->n = 1;
    node->keys[0] = key;
    node->children[0] = left;
    node->children[1] = right;
    node->children[2] = NULL;
    node->isLeaf = 1;
    if (left || right) node->isLeaf = 0;
    return node;
}

// Utility to insert key into node
void insertKeyInNode(Node* node, int key, Node* child) {
    if (key < node->keys[0]) {
        node->keys[1] = node->keys[0];
        node->keys[0] = key;
        node->children[2] = node->children[1];
        node->children[1] = child;
    } else {
        node->keys[1] = key;
        node->children[2] = child;
    }
    node->n++;
}

// Recursive insert helper
Node* insertRec(Node* root, int key, int* promoteKey, Node** promoteNode) {
    if (root == NULL)
        return createNode(key, NULL, NULL);

    if (root->isLeaf) {
        if (root->n == 1) {
            insertKeyInNode(root, key, NULL);
            return NULL;
        } else {
            // Need to split
            int midKey = (key < root->keys[0]) ? root->keys[0] :
                         (key < root->keys[1]) ? key : root->keys[1];
            int leftKey = (key < root->keys[0]) ? key : root->keys[0];
            int rightKey = (key > root->keys[1]) ? key : root->keys[1];

            *promoteKey = midKey;
            *promoteNode = createNode(rightKey, NULL, NULL);
            root->n = 1;
            root->keys[0] = leftKey;
            root->children[0] = root->children[1] = root->children[2] = NULL;
            return root;
        }
    } else {
        int i = (key < root->keys[0]) ? 0 : (root->n == 1 || key < root->keys[1]) ? 1 : 2;
        int newKey;
        Node* newChild = NULL;
        Node* result = insertRec(root->children[i], key, &newKey, &newChild);
        if (newChild == NULL)
            return NULL;

        if (root->n == 1) {
            insertKeyInNode(root, newKey, newChild);
            return NULL;
        } else {
            // Split internal node
            int midKey = (i == 0) ? root->keys[0] :
                         (i == 1) ? newKey : root->keys[1];

            Node* left = createNode((i == 0) ? newKey : root->keys[0], NULL, NULL);
            left->isLeaf = 0;
            left->children[0] = (i == 0) ? newChild : root->children[0];
            left->children[1] = (i == 0) ? root->children[0] : (i == 1 ? root->children[0] : root->children[1]);

            Node* right = createNode((i == 2) ? newKey : root->keys[1], NULL, NULL);
            right->isLeaf = 0;
            right->children[0] = (i == 2) ? root->children[2] : newChild;
            right->children[1] = (i == 2) ? newChild : root->children[2];

            *promoteKey = midKey;
            *promoteNode = right;
            return left;
        }
    }
}

// Insert key into 2-3 tree
Node* insert(Node* root, int key) {
    int newKey;
    Node* newNode = NULL;
    Node* newRoot = insertRec(root, key, &newKey, &newNode);
    if (newNode != NULL) {
        // Tree grew in height
        Node* newParent = createNode(newKey, newRoot, newNode);
        newParent->isLeaf = 0;
        return newParent;
    }
    return newRoot ? newRoot : root;
}

// Inorder traversal
void inorder(Node* root) {
    if (root == NULL) return;
    if (root->n == 1) {
        inorder(root->children[0]);
        printf("%d ", root->keys[0]);
        inorder(root->children[1]);
    } else {
        inorder(root->children[0]);
        printf("%d ", root->keys[0]);
        inorder(root->children[1]);
        printf("%d ", root->keys[1]);
        inorder(root->children[2]);
    }
}

// Main function
int main() {
    Node* root = NULL;
    int key;
    printf("Enter keys to insert into 2-3 Tree (-1 to stop):\n");
    while (1) {
        scanf("%d", &key);
        if (key == -1) break;
        root = insert(root, key);
        printf("Inorder: ");
        inorder(root);
        printf("\n");
    }
    printf("Final Inorder Traversal: ");
    inorder(root);
    printf("\n");
    return 0;
}
