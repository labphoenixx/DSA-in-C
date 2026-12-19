// 2) Floor Value in a Binary Search Tree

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

// S3: Insert node in BST at the right position (as in correct)
struct Node *insertNode(struct Node *root, int data)
{
    if (root == NULL)
    {
        return createNode(data);
    }

    // Otherwise compare left (if < then insert) and right(if > then insert it there)
    if (data < root->data)
    {
        root->left = insertNode(root->left, data);
    }
    else if (data > root->data)
    {
        root->right = insertNode(root->right, data);
    }

    return root;
    // Important!!!
}

// S4: Create the floor function
/* Defn:  The floor of X is
defined as the greatest key in the BST that is less than or equal to X. If there is no key in the
BST smaller than or equal to X, output -1*/
int findFloor(struct Node *root, int X)
{
    int floor = -1;
    // if no floor (X) is found

    while (root != NULL)
    {
        // Case 1: exact match
        if (root->data == X)
        {
            return root->data;
        }
        // Case 2: If X's smaller than root's data, then check left subtree
        else if (X < root->data)
        {
            root = root->left;
        }
        // Case 3: X is gretaer than root's value, so check right subtree
        else
        {
            floor = root->data; // Save the current node's data as potential floor value
            root = root->right;
        }
    }

    return floor;
    // imp
    // Case 4: If we exit the loop without finding an exact match, return the last recorded floor value (which could be -1 if no valid floor was found)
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

    int X;
    scanf("%d", &X);

    printf("\n%d\n", findFloor(root, X));

    return 0;
}