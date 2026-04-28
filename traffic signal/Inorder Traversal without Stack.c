#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 1. Structure Definition
struct Node {
    int data;
    struct Node *left, *right;
    bool isThreaded; // True if 'right' is a Thread, False if it's a real child
};

// 2. Create Node
struct Node* createNode(int val) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = val;
    n->left = n->right = NULL;
    n->isThreaded = false;
    return n;
}

// 3. Insert into Threaded BST
struct Node* insert(struct Node* root, int val) {
    // Case 1: Tree is empty
    if (root == NULL) return createNode(val);

    struct Node *ptr = root;
    struct Node *parent = NULL;

    // Standard BST Search to find parent
    while (ptr != NULL) {
        if (val == ptr->data) {
            printf("Duplicate Key!\n");
            return root;
        }
        parent = ptr;
        if (val < ptr->data) {
            if (ptr->left != NULL) ptr = ptr->left;
            else break;
        } else {
            // Check isThreaded to stop going down threads
            if (!ptr->isThreaded) ptr = ptr->right;
            else break;
        }
    }

    // Create the new node
    struct Node *newNode = createNode(val);
    newNode->isThreaded = true; // New nodes start with a thread

    // Case 2: Insert as Left Child
    if (val < parent->data) {
        newNode->left = parent->left;
        newNode->right = parent; // Point back to parent (Successor)
        parent->left = newNode;
    }
    // Case 3: Insert as Right Child
    else {
        newNode->left = NULL;
        newNode->right = parent->right; // Inherit parent's thread
        parent->right = newNode;
        parent->isThreaded = false; // Parent now has a real child
    }

    return root;
}

// 4. Inorder Traversal using Threads (No Recursion!)
// Logic: Go to leftmost, then follow threads/links right.
void inorder(struct Node* root) {
    if (root == NULL) return;

    struct Node* ptr = root;

    // Step 1: Go to Leftmost node
    while (ptr->left != NULL)
        ptr = ptr->left;

    // Step 2: Traverse
    while (ptr != NULL) {
        printf("%d ", ptr->data);

        // If it's a thread, follow it to Successor
        if (ptr->isThreaded) {
            ptr = ptr->right;
        }
        // If real child, go to right child, then find IT'S leftmost
        else {
            ptr = ptr->right;
            while (ptr != NULL && ptr->left != NULL)
                ptr = ptr->left;
        }
    }
}

// 5. Main Driver
int main() {
    struct Node* root = NULL;
    int n, val;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for(int i=0; i<n; i++) {
        printf("Enter value: ");
        scanf("%d", &val);
        root = insert(root, val);
    }

    printf("Inorder Traversal (via Threads): ");
    inorder(root);
    printf("\n");

    return 0;
}
