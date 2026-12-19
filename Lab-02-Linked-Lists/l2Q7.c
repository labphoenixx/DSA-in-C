#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

// Helper to create a new node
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
    scanf("%d", &n);

    if (n == 0)
        return 0; // Handle empty list case

    // 1. Build the initial list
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

    // Read X (the value to move to the end)
    int X;
    scanf("%d", &X);

    // 2. The Logic: Create two "buckets" using dummy nodes
    struct Node nonX_dummy; // Bucket for numbers != X
    struct Node isX_dummy;  // Bucket for numbers == X

    // Initialize tails to point to the dummies
    struct Node *nonX_tail = &nonX_dummy;
    struct Node *isX_tail = &isX_dummy;

    nonX_dummy.next = NULL;
    isX_dummy.next = NULL;

    struct Node *curr = head;

    while (curr != NULL)
    {
        if (curr->data == X)
        {
            // Add to the X bucket
            isX_tail->next = curr;
            isX_tail = curr;
        }
        else
        {
            // Add to the Non-X bucket
            nonX_tail->next = curr;
            nonX_tail = curr;
        }
        curr = curr->next;
    }

    // 3. Connect the two buckets
    // Connect the tail of the "Non-X" list to the head of the "X" list
    nonX_tail->next = isX_dummy.next;

    // IMPORTANT: The last node of the "X" list is now the end of the entire list.
    // We must ensure it points to NULL, otherwise it might loop back.
    isX_tail->next = NULL;

    // 4. Print the result
    // The real result starts after the nonX dummy node
    struct Node *result = nonX_dummy.next;

    while (result != NULL)
    {
        printf("%d ", result->data);
        result = result->next;
    }

    return 0;
}