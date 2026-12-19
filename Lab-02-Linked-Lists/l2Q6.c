#include <stdio.h>
#include <stdlib.h>

// 1. Define the Node structure
struct Node
{
    int data;
    struct Node *next;
};

// Helper function to create a new node
struct Node *createNode(int data)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

int main()
{
    int n;
    // Read the number of elements
    scanf("%d", &n);

    // If list is empty, exit
    if (n == 0)
        return 0;

    // 2. Build the Linked List
    struct Node *head = NULL;
    struct Node *tail = NULL;

    for (int i = 0; i < n; i++)
    {
        int val;
        scanf("%d", &val);
        struct Node *newNode = createNode(val);

        if (head == NULL)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    // 3. The Filtering Logic
    struct Node *current = head;

    // We look ahead, so we need current AND current->next to exist
    while (current != NULL && current->next != NULL)
    {

        // Compare current value with the NEXT value
        if (current->next->data <= current->data)
        {

            // DELETE CASE: The next node is smaller/equal, so remove it.
            struct Node *temp = current->next;

            // Skip the 'temp' node
            current->next = current->next->next;

            // Free the memory
            free(temp);

            // CRITICAL STEP: Do NOT move 'current' forward yet.
            // We must check the *new* neighbor against the same 'current'
            // in the next iteration.
        }
        else
        {
            // KEEP CASE: The next node is larger, so it belongs in the list.
            // Move our pointer forward to that node.
            current = current->next;
        }
    }

    // 4. Print the Modified List
    struct Node *temp = head;
    while (temp != NULL)
    {
        printf("%d", temp->data);
        if (temp->next != NULL)
            printf(" -> "); // Formatting match
        temp = temp->next;
    }
    printf("\n");

    return 0;
}
