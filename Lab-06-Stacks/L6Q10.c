// Sparse Adjacency Matrix to Multi-Linked List (Undirected Graph)

#include <stdio.h>
#include <stdlib.h>

// Modified linked list node
typedef struct Node
{
    int id;
    struct Node *down;  // Vertical pointer
    struct Node *right; // Horizontal pointer
} Node;

// Helper function:
Node *createNode(int id)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->id = id;
    newNode->down = NULL;
    newNode->right = NULL;
    return newNode;
}

int main()
{
    int V;
    // Num of vertices
    scanf("%d", &V);

    Node *head = NULL;         // top left corner of the grid
    Node *current_down = NULL; // Pointer to traverse the vertical backbone

    // Read matrix row by row:
    for (int i = 0; i < V; i++)
    {

        // 1. create backbone node for vertex i
        Node *rowHead = createNode(i);
        if (head == NULL)
        {
            head = rowHead;      // First node becomes head
            current_down = head; // Initialize vertical pointer
        }
        else
        {
            current_down->down = rowHead;      // Link vertically
            current_down = current_down->down; // Move down
        }

        // 2. Read adjacency info for vertex i
        Node *current_right = rowHead; // Pointer to build horizontal links

        for (int j = 0; j < V; j++)
        {
            int isConnected;
            scanf("%d", &isConnected);

            if (isConnected)
            {
                // create node and move on to the next right node:
                current_right->right = createNode(j);
                current_right = current_right->right;
            }
        }
    }

    // print it
    Node *vertical_ptr = head;

    while (vertical_ptr != NULL)
    {
        Node *horizontal_ptr = vertical_ptr;

        while (horizontal_ptr != NULL)
        {
            if (horizontal_ptr == vertical_ptr)
            {
                printf("%d ", horizontal_ptr->id); // Print vertex id
            }
            else
            {
                printf("-> %d ", horizontal_ptr->id); // Print connected vertex id
            }
            horizontal_ptr = horizontal_ptr->right; // Move right
        }
        printf("\n");

        if (vertical_ptr->down != NULL)
        {
            printf("| \n"); // Visual separator for vertical links
        }

        vertical_ptr = vertical_ptr->down; // Move down
    }

    return 0;
}