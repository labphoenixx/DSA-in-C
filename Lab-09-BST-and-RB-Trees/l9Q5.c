// 5) Count Children

#include <stdio.h>
#include <stdlib.h>

// Define the structure for a BST node
struct Node
{
    int data;
    struct Node *left;
    struct Node *right;
};

// Function to create a new tree node
struct Node *createNode(int data)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function to insert a value into the BST
struct Node *insert(struct Node *root, int data)
{
    if (root == NULL)
    {
        return createNode(data);
    }

    if (data < root->data)
    {
        root->left = insert(root->left, data);
    }
    else if (data > root->data)
    {
        root->right = insert(root->right, data);
    }

    return root;
}

// Function to search for a specific node in the tree
struct Node *search(struct Node *root, int target)
{
    // Base Cases: root is null or key is present at root
    if (root == NULL || root->data == target)
    {
        return root;
    }

    // Key is greater than root's key, so look Right
    if (root->data < target)
    {
        return search(root->right, target);
    }

    // Key is smaller than root's key, so look Left
    return search(root->left, target);
}

// Function to count the total number of nodes in a subtree
int countNodes(struct Node *root)
{
    // An empty branch has 0 nodes
    if (root == NULL)
    {
        return 0;
    }

    // The total size is: You (1) + Your Left Family + Your Right Family
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int main()
{
    int n;

    // Read the number of elements
    if (scanf("%d", &n) != 1)
    {
        return 1;
    }

    // We need an array to remember the exact order the numbers were typed in
    int *original_order = (int *)malloc(n * sizeof(int));
    struct Node *root = NULL;

    // Read elements, save them in the array, and construct the BST
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &original_order[i]);
        root = insert(root, original_order[i]);
    }

    // Process each node in the exact order they were given
    for (int i = 0; i < n; i++)
    {

        // Step 1: Find where this specific number is sitting in the tree
        struct Node *targetNode = search(root, original_order[i]);

        // Step 2: Count the size of its entire family branch
        int totalFamilySize = countNodes(targetNode);

        // Step 3: The "children/descendants" count is the total size minus the parent itself
        int descendants = totalFamilySize - 1;

        // Print the result followed by a space
        printf("%d ", descendants);
    }

    printf("\n");

    // Free the allocated array
    free(original_order);

    return 0;
}