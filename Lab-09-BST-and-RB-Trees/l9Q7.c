// 7) Kth smallest element in a BST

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

// S4: recursive function to find kth smallest element
//*k and *res cuz they're updated with every recursion
void KthSmallest(struct Node *root, int *k, int *res)
{

    // Base case: if root is NULL, return
    if (root == NULL || *k <= 0)
    {
        return;
    }

    // 1. go left
    KthSmallest(root->left, k, res);

    // 2. process current node
    (*k)--; // decrement k by 1 (we've found one more smaller element)
    if (*k == 0)
    {
        // thus, we have our result!
        *res = root->data;
        return;
    }

    // 3. go right (if we haven't found the kth smallest element yet)
    KthSmallest(root->right, k, res);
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

    int K;
    scanf("%d", &K);

    int result = -1;
    KthSmallest(root, &K, &result);

    printf("\n%d\n", result);

    return 0;
}