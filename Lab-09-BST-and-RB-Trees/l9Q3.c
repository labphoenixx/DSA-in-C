// 3) Count Nodes within a Range [L, R]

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

// S4: create count nodes funcn
int countNode(struct Node *root, int L, int R)
{
    // Bse case: if root is NULL, return 0
    if (root == NULL)
    {
        return 0;
    }

    // If root's data is in the range [L, R], count it and continue to both subtrees
    if (root->data >= L && root->data <= R)
    {
        return 1 + countNode(root->left, L, R) + countNode(root->right, L, R);
    }

    else if (root->data < L)
    {
        // then it's in the right subtree
        return countNode(root->right, L, R);
    }

    else
    {
        // it's in the left subtree
        return countNode(root->left, L, R);
    }
}

// S5: main funcn
int main()
{
    int N, L, R;
    scanf("%d", &N);

    struct Node *root = NULL;

    while (N--)
    {
        int data;
        scanf("%d", &data);
        root = insertNode(root, data);
    }

    scanf("%d %d", &L, &R);

    printf("\n%d\n", countNode(root, L, R));

    return 0;
}