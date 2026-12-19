#include <stdio.h>
#include <stdlib.h>

// Define the struct of the BST
struct Node
{
    int data;
    struct Node *left;
    struct Node *right;
};

// S2: create node function
struct Node *createNode(int data)
{
    struct Node *new = (struct Node *)malloc(sizeof(struct Node));
    new->data = data;
    new->left = NULL;
    new->right = NULL;
    return new;
}

// S3: Insert node in BST
struct Node *insertNode(struct Node *root, int data)
{
    if (root == NULL)
    {
        return createNode(data);
    }

    if (data < root->data)
    {
        root->left = insertNode(root->left, data);
    }
    else if (data > root->data)
    {
        root->right = insertNode(root->right, data);
    }

    return root;
}

// S4: Create the zig-zag traversal function
void printZigZag(struct Node *root, int N)
{
    if (root == NULL)
    {
        return;
    }

    // FIXED: Capitalized 'Node' to fix the compiler warning
    struct Node **queue = (struct Node **)malloc(N * sizeof(struct Node *));
    int head = 0, tail = 0;

    int *level_values = (int *)malloc(N * sizeof(int));

    // DF left to right = 1, right to left = 0
    int leftToRight = 1;

    // Push the root into the queue
    queue[tail] = root;
    tail++;

    // Process it when queue isn't empty
    while (head < tail)
    {
        int levelSize = tail - head;

        // FIXED: Loop exactly 'levelSize' times, not 'N' times
        for (int i = 0; i < levelSize; i++)
        {
            struct Node *current = queue[head];
            head++;

            level_values[i] = current->data;

            if (current->left != NULL)
            {
                queue[tail++] = current->left;
            }
            if (current->right != NULL)
            {
                queue[tail++] = current->right;
            }
        }

        if (leftToRight)
        {
            for (int i = 0; i < levelSize; i++)
            {
                printf("%d ", level_values[i]);
            }
        }
        else
        {
            for (int i = levelSize - 1; i >= 0; i--)
            {
                printf("%d ", level_values[i]);
            }
        }

        // toggle direction
        leftToRight = 1 - leftToRight;
    }

    // Good practice: free allocated memory
    free(queue);
    free(level_values);
}

int main()
{
    int N;
    scanf("%d", &N);

    struct Node *root = NULL;

    // FIXED: Used a for loop so 'N' retains its original value
    for (int i = 0; i < N; i++)
    {
        int data;
        scanf("%d", &data);
        root = insertNode(root, data);
    }

    printZigZag(root, N);
    printf("\n");

    return 0;
}