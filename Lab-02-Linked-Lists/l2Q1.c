#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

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

// Helper: Reverse a linked list (Standard Interview Question!)
struct Node *reverseList(struct Node *head)
{
    struct Node *prev = NULL;
    struct Node *current = head;
    struct Node *next = NULL;

    while (current != NULL)
    {
        next = current->next; // Save next
        current->next = prev; // Reverse arrow
        prev = current;       // Move prev forward
        current = next;       // Move current forward
    }
    return prev; // New head of the reversed list
}

// The Core Logic: Check Palindrome
bool isPalindrome(struct Node *head)
{
    if (head == NULL || head->next == NULL)
        return true;

    // Step 1: Find the Middle using Slow/Fast pointers
    struct Node *slow = head;
    struct Node *fast = head;

    while (fast->next != NULL && fast->next->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    // 'slow' is now at the middle (or just before the second half)

    // Step 2: Reverse the second half
    struct Node *secondHalf = reverseList(slow->next);

    // Step 3: Compare the two halves
    struct Node *p1 = head;
    struct Node *p2 = secondHalf;
    bool valid = true;

    while (p2 != NULL)
    {
        if (p1->data != p2->data)
        {
            valid = false;
            break;
        }
        p1 = p1->next;
        p2 = p2->next;
    }

    // (Optional Step 4: Restore the list by reversing secondHalf again)
    // reverseList(secondHalf);

    return valid;
}

int main()
{
    int n, val;
    struct Node *head = NULL;
    struct Node *tail = NULL;

    // Input N
    scanf("%d", &n);

    // Input List Elements
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &val);
        struct Node *newNode = createNode(val);

        // Efficiently add to the end using a 'tail' pointer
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

    // Check and Print
    if (isPalindrome(head))
    {
        printf("True\n");
    }
    else
    {
        printf("False\n");
    }

    return 0;
}