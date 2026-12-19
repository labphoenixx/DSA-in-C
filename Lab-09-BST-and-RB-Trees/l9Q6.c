// 6) Path Sum

/* We actually solve it using 1st question's function too! so GG */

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

// S4: find LCA function (same as Q1 except return thype is Node* instead of int)
struct Node *findLCA(struct Node *root, int U, int V)
{
    // If root is NULL, return -1 (indicating LCA not found)
    if (root == NULL)
    {
        return NULL;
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

    return root; // This is the LCA
}

// S5: walk down the path and sum
int sumPath(struct Node *start, int target)
{
    int sum = 0;
    struct Node *current = start;

    while (current != NULL)
    {
        // go down just like you would normally search for a node in a BST
        sum += current->data;

        if (target == current->data)
        {
            break;
        }

        else if (target < current->data)
            current = current->left;

        else
            current = current->right;
    }

    return sum;
}

// S6: main funcn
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

    int A, B;
    scanf("%d %d", &A, &B);

    struct Node *lca = findLCA(root, A, B);
    // simplifies our problem a lot!!!!!!
    int sumToA = sumPath(lca, A);
    int sumToB = sumPath(lca, B);

    int totalSum = sumToA + sumToB - lca->data; // we subtract lca because it's added twice in the above two sums
    //(A U B) = A + B - (A n B)

    printf("\n%d\n", totalSum);

    return 0;
}