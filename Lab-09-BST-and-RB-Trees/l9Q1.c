// 1) Lowest Common Ancestor (LCA) in a BST

#include <stdio.h>
#include <stdlib.h>

// s1: Define a BST node
struct Node
{
    int data;
    struct Node *left;
    struct Node *right;
};

// S2: create a node in BST
struct Node *createNode(int data)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// S3: Insert the node in BST
struct Node *insertNode(struct Node *root, int data)
{
    // If there's no root then create a new node and return it
    if (root == NULL)
    {
        return createNode(data);
    }

    // Otherewise: use recursion to insert the node in the correct position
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

// S4: Create the LCA function
int findLCA(struct Node *root, int U, int V)
{
    // If root is NULL, return -1 (indicating LCA not found)
    if (root == NULL)
    {
        return -1;
    }

    // If both U and V are smaller than root's data, then LCA lies in left subtree
    if (U < root->data && V < root->data)
    {
        return findLCA(root->left, U, V);
    }

    // vice versa: lies on the right
    if (U > root->data && V > root->data)
    {
        return findLCA(root->right, U, V);
    }

    return root->data; // This is the LCA
}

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

    int U, V;
    scanf("%d %d", &U, &V);

    printf("\n%d\n", findLCA(root, U, V));

    return 0;
}
