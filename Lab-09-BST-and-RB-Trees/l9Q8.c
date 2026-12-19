// 8) Inorder successor in BST

#include <stdio.h>
#include <stdlib.h>

// S1: Define the BST node
struct Node
{
    int data;
    struct Node *left;
    struct Node *right;
};

// S2: Create the node
struct Node *createNode(int data)
{
    struct Node *newN = (struct Node *)malloc(sizeof(struct Node));
    newN->data = data;
    newN->left = NULL;
    newN->right = NULL;
    return newN;
}

// S3: Insert node at correct position in BST
struct Node *insertNode(struct Node *root, int data)
{
    // If no root, create the node
    if (root == NULL)
    {
        return createNode(data);
    }

    // else: compare left and right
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

// S4: The better deal search!!! for inorder successor
int inorderSuccessor(struct Node *root, int X)
{
    int succ = -1; // Assume initially that there's no successor

    while (root != NULL)
    {
        if (root->data > X)
        {
            // the number is strictly greater than X so it's a potential successor
            // save it now!!!
            succ = root->data;
            // check if there's a smaller successor by going left
            root = root->left;
        }
        else
        {
            // Number's smaller than X so ain't the successor. so go to big number area (RIGHT)
            root = root->right;
        }
    }

    return succ;
}

// S5: main funcn
int main()
{
    int N;
    scanf("%d", &N);

    struct Node *root = NULL;

    while (N--)
    {
        int data;
        scanf("%d", &data);
        root = insertNode(root, data);
    }

    int X;
    scanf("%d", &X);

    printf("\n%d\n", inorderSuccessor(root, X));

    return 0;
}