#include <stdio.h>
#include <stdlib.h>

// 1. Define the Node
struct Node
{
    int data;
    struct Node *next;
};

// Helper: Create a new node
struct Node *createNode(int val)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->next = NULL;
    return newNode;
}

// Helper: Print list
void printList(struct Node *head)
{
    while (head != NULL)
    {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

// The Core Logic: Rotate Right
struct Node *rotateRight(struct Node *head, int k)
{
    if (head == NULL || head->next == NULL || k == 0)
    {
        return head; // No rotation needed for empty/single lists
    }

    // Step 1: Find Length and make it a RING
    struct Node *current = head;
    int n = 1; // Start count at 1 since we are at head

    // Walk to the very last node
    while (current->next != NULL)
    {
        current = current->next;
        n++;
    }

    // Connect the tail to the head (Make the Ring)
    current->next = head;

    // Step 2: Find the new cut position
    k = k % n;                  // Handle cases where k > n
    int stepsToNewTail = n - k; // The new tail is at (n-k)

    // Step 3: Walk to the new tail and break the ring
    struct Node *newTail = head;
    for (int i = 1; i < stepsToNewTail; i++)
    {
        newTail = newTail->next;
    }

    // The new head is just the next node
    struct Node *newHead = newTail->next;

    // Cut the ring
    newTail->next = NULL;

    return newHead;
}

int main()
{
    int n, k, val;
    struct Node *head = NULL, *tail = NULL;

    // Input Size
    scanf("%d", &n);

    // Input List Elements
    for (int i = 0; i < n; i++)
    {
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

    // Input K (Number of rotations)
    scanf("%d", &k);

    // Rotate and Print
    head = rotateRight(head, k);
    printList(head);

    return 0;
}