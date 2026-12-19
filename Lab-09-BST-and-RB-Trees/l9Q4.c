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

// Array-based Zig-Zag Traversal
void printZigZag(struct Node *root, int n)
{
    if (root == NULL)
    {
        return;
    }

    // Array to act as our Queue (will hold exactly 'n' nodes eventually)
    struct Node **queue = (struct Node **)malloc(n * sizeof(struct Node *));
    int head = 0;
    int tail = 0;

    // Array to temporarily hold the values of the current level
    int *level_vals = (int *)malloc(n * sizeof(int));

    // Direction flag: 1 for Left-to-Right, 0 for Right-to-Left
    int leftToRight = 1;

    // Push the root into the queue
    queue[tail] = root;
    tail++;

    // Process nodes while the queue is not empty
    while (head < tail)
    {
        // Calculate how many nodes are on the current level
        int level_size = tail - head;

        // 1. Snapshot the current level
        for (int i = 0; i < level_size; i++)
        {
            // Pop the front node from the queue
            struct Node *current = queue[head];
            head++;

            // Save its value in our temporary level array
            level_vals[i] = current->data;

            // Push its children into the queue for the NEXT level
            if (current->left != NULL)
            {
                queue[tail] = current->left;
                tail++;
            }
            if (current->right != NULL)
            {
                queue[tail] = current->right;
                tail++;
            }
        }

        // 2. Print the snapshot based on the current direction
        if (leftToRight == 1)
        {
            // Print forwards
            for (int i = 0; i < level_size; i++)
            {
                printf("%d ", level_vals[i]);
            }
        }
        else
        {
            // Print backwards
            for (int i = level_size - 1; i >= 0; i--)
            {
                printf("%d ", level_vals[i]);
            }
        }

        // 3. Flip the direction for the next level
        if (leftToRight == 1)
        {
            leftToRight = 0;
        }
        else
        {
            leftToRight = 1;
        }
    }

    printf("\n");

    // Free allocated memory
    free(queue);
    free(level_vals);
}

int main()
{
    int n;

    // Read the number of elements
    if (scanf("%d", &n) != 1)
    {
        return 1;
    }

    struct Node *root = NULL;

    // Read elements and construct the BST
    for (int i = 0; i < n; i++)
    {
        int val;
        scanf("%d", &val);
        root = insert(root, val);
    }

    // Perform the zig-zag traversal
    printZigZag(root, n);

    return 0;
}