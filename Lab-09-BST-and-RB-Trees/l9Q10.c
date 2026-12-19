// 10) Subtree sum in BST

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
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// S3: Insert node at correct position in BST
struct Node *insert(struct Node *root, int data)
{
    // If no root, create node
    if (root == NULL)
        return createNode(data);

    // else: compare left and right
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

// S4: Create a search function for the node we want to find the subtree sum of
struct Node *search(struct Node *root, int target)
{
    // Base case: root's null or target is root
    if (root == NULL || root->data == target)
        return root;

    // if target is lesser than root, look left
    if (target < root->data)
        return search(root->left, target);

    if (target > root->data)
        return search(root->right, target);
}

// S5: subtree sum funcn
int subtreeSum(struct Node *start)
{
    if (start == NULL)
        return 0;

    // Else return it as sum of left and right tree and the data itself
    return start->data + subtreeSum(start->left) + subtreeSum(start->right);
}

// S6: main func
int main()
{
    int N;
    scanf("%d", &N);

    struct Node *root = NULL;

    // Read the elements and construct the BST
    while (N--)
    {
        int data;
        scanf("%d", &data);
        root = insert(root, data);
    }

    int target;
    scanf("%d", &target);

    struct Node *targetNode = search(root, target);
    printf("\n%d\n", subtreeSum(targetNode));

    return 0;
}