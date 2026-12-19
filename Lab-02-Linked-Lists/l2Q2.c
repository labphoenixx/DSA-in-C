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

// The Core Logic: Segregate Even and Odd
struct Node *segregateEvenOdd(struct Node *head)
{
    // Create 'Head' and 'Tail' pointers for two separate lists
    struct Node *evenStart = NULL, *evenEnd = NULL;
    struct Node *oddStart = NULL, *oddEnd = NULL;

    struct Node *curr = head;

    while (curr != NULL)
    {
        int val = curr->data;

        // If Even: Add to Even List
        if (val % 2 == 0)
        {
            if (evenStart == NULL)
            { // First even element
                evenStart = curr;
                evenEnd = curr;
            }
            else
            {
                evenEnd->next = curr;
                evenEnd = evenEnd->next;
            }
        }
        // If Odd: Add to Odd List
        else
        {
            if (oddStart == NULL)
            { // First odd element
                oddStart = curr;
                oddEnd = curr;
            }
            else
            {
                oddEnd->next = curr;
                oddEnd = oddEnd->next;
            }
        }

        // Move to next node
        curr = curr->next;
    }

    // Connect the two lists together

    // Case 1: No even numbers were found
    if (evenStart == NULL)
    {
        return oddStart;
    }

    // Case 2: Join Even End -> Odd Start
    evenEnd->next = oddStart;

    // Case 3: Ensure the new tail ends properly (prevent cycles)
    if (oddEnd != NULL)
    {
        oddEnd->next = NULL;
    }

    return evenStart; // Return the start of the even list
}

int main()
{
    int n, val;
    struct Node *head = NULL, *tail = NULL;

    // Input Size
    scanf("%d", &n);

    // Input Elements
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

    // Transform and Print
    head = segregateEvenOdd(head);
    printList(head);

    return 0;
}