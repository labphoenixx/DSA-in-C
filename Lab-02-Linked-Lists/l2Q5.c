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

/* // The Core Logic: Swap Pairs Recursively
struct Node *swapPairs(struct Node *head)
{
    // Base Case: If list is empty or has only one node, nothing to swap
    if (head == NULL || head->next == NULL)
    {
        return head;
    }

    // Identify the two nodes to be swapped
    struct Node *first = head;
    struct Node *second = head->next;

    // Step 1: The 'first' node points to the result of swapping the REST of the list
    first->next = swapPairs(second->next);

    // Step 2: The 'second' node points back to the first
    second->next = first;

    // Step 3: The 'second' node is now the new head of this pair
    return second;
} */

// My method: using an iterative dummy node
//(I'll use 3 ptrs first, second and prev to get my swapped pairs)
//  The Core Logic: Iterative Swap in Pairs
struct Node *swapPairs(struct Node *head)
{
    // If list is empty or has only one node, no swaps are possible
    if (head == NULL || head->next == NULL)
    {
        return head;
    }

    // Create a dummy node to simplify the 'prev' pointer logic for the first pair
    struct Node dummy;
    dummy.next = head;
    struct Node *prev = &dummy;

    // Loop as long as there is a pair (two nodes) available to swap
    while (prev->next != NULL && prev->next->next != NULL)
    {
        // Identify the pair to be swapped
        struct Node *first = prev->next;
        struct Node *second = first->next;

        // --- THE SWAP STEPS ---
        // 1. Connect 'first' to the node after 'second'
        first->next = second->next;

        // 2. Point 'second' back to 'first'
        second->next = first;

        // 3. Connect the previous part of the list to the NEW start of this pair (second)
        prev->next = second;

        // --- MOVE FORWARD ---
        // Move 'prev' to the end of the current swapped pair (which is 'first')
        // This prepares it to point to the head of the next pair in the next loop
        prev = first;
    }

    return dummy.next; // The actual new head of the list
}

// Afaik iterative approach is more efficient in terms of space complexity
//(O(1) vs O(n)for recursive) while time complexity is the same.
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

    // Swap and Print
    head = swapPairs(head);
    printList(head);

    return 0;
}