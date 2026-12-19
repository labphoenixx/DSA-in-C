#include <stdio.h>
#include <stdlib.h>

// Define Colors for Red-Black Tree
typedef enum
{
    RED,
    BLACK
} Color;

// Red-Black Tree node structure
typedef struct Node
{
    int data;
    Color color;
    struct Node *parent;
    struct Node *left;
    struct Node *right;
} Node;

// Create a new Red-Black Tree node
Node *createNode(int data)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->color = RED; // New nodes are always RED
    newNode->parent = NULL;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function to get the color of a node (NULL nodes are BLACK)
Color getColor(Node *node)
{
    if (node == NULL)
    {
        return BLACK;
    }
    return node->color;
}

// Function to set the color of a node
void setColor(Node *node, Color color)
{
    if (node == NULL)
    {
        return;
    }
    node->color = color;
}

// Left Rotation
void leftRotate(Node **root, Node *x)
{
    Node *y = x->right;
    x->right = y->left;
    if (y->left != NULL)
    {
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent == NULL)
    {
        *root = y;
    }
    else if (x == x->parent->left)
    {
        x->parent->left = y;
    }
    else
    {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

// Right Rotation
void rightRotate(Node **root, Node *y)
{
    Node *x = y->left;
    y->left = x->right;
    if (x->right != NULL)
    {
        x->right->parent = y;
    }
    x->parent = y->parent;
    if (y->parent == NULL)
    {
        *root = x;
    }
    else if (y == y->parent->left)
    {
        y->parent->left = x;
    }
    else
    {
        y->parent->right = x;
    }
    x->right = y;
    y->parent = x;
}

// Fix violations after insertion
void fixInsert(Node **root, Node *k)
{
    Node *u; // Uncle
    while (k->parent != NULL && getColor(k->parent) == RED)
    {
        if (k->parent == k->parent->parent->left)
        {
            u = k->parent->parent->right;
            if (getColor(u) == RED)
            {
                // Case 3.1: Uncle is RED
                setColor(k->parent, BLACK);
                setColor(u, BLACK);
                setColor(k->parent->parent, RED);
                k = k->parent->parent;
            }
            else
            {
                // Case 3.2: Uncle is BLACK
                if (k == k->parent->right)
                {
                    k = k->parent;
                    leftRotate(root, k);
                }
                // Case 3.3: Uncle is BLACK, and k is a left child
                setColor(k->parent, BLACK);
                setColor(k->parent->parent, RED);
                rightRotate(root, k->parent->parent);
            }
        }
        else
        {
            u = k->parent->parent->left;
            if (getColor(u) == RED)
            {
                // Case 3.1: Uncle is RED
                setColor(k->parent, BLACK);
                setColor(u, BLACK);
                setColor(k->parent->parent, RED);
                k = k->parent->parent;
            }
            else
            {
                // Case 3.2: Uncle is BLACK
                if (k == k->parent->left)
                {
                    k = k->parent;
                    rightRotate(root, k);
                }
                // Case 3.3: Uncle is BLACK, and k is a right child
                setColor(k->parent, BLACK);
                setColor(k->parent->parent, RED);
                leftRotate(root, k->parent->parent);
            }
        }
    }
    setColor(*root, BLACK);
}

// Insert a new node into the Red-Black Tree
Node *insert(Node **root, int data)
{
    Node *newNode = createNode(data);
    Node *y = NULL;
    Node *x = *root;

    while (x != NULL)
    {
        y = x;
        if (newNode->data < x->data)
        {
            x = x->left;
        }
        else
        {
            x = x->right;
        }
    }

    newNode->parent = y;
    if (y == NULL)
    {
        *root = newNode;
    }
    else if (newNode->data < y->data)
    {
        y->left = newNode;
    }
    else
    {
        y->right = newNode;
    }

    fixInsert(root, newNode);
    return newNode;
}

// Calculate the black height of the Red-Black Tree
int blackHeight(Node *node)
{
    int height = 0;
    while (node != NULL)
    {
        if (node->color == BLACK)
        {
            height++;
        }
        node = node->left; // Traverse down the left side to a NULL leaf
    }
    return height;
}

// Main function
int main()
{
    int N;
    scanf("%d", &N);

    Node *root = NULL;

    for (int i = 0; i < N; i++)
    {
        int data;
        scanf("%d", &data);
        insert(&root, data);
    }

    printf("%d\n", blackHeight(root));

    return 0;
}
