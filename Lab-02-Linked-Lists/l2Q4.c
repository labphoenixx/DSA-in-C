#include <stdio.h>
#include <stdlib.h>

// 1. Define the basics: struct Node
struct Node
{
    int data;
    struct Node *next;
};

// Helper function to create a new node easily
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
    // Read list size
    scanf("%d", &n);

    // Corner case: If list is empty, just exit
    if (n == 0)
        return 0;

    // 2. Build the Linked List from input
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

    // 3. The Main Logic: Insert After Two (Sum & Skip)
    struct Node *current = head;

    // Loop as long as we have a pair (current AND current->next exist)
    while (current != NULL && current->next != NULL)
    {

        // A. Identify the pair
        struct Node *first = current;
        struct Node *second = current->next;

        // B. Calculate Sum
        int sum = first->data + second->data;
        struct Node *sumNode = createNode(sum);

        // C. Insert sumNode AFTER second
        // Connection: first -> second -> sumNode -> (rest of list)
        sumNode->next = second->next; // Point sumNode to the rest of the list
        second->next = sumNode;       // Point second to sumNode

        // D. Move to next pair (Skip the new node)
        // The next pair starts AFTER the sumNode we just added
        current = sumNode->next;
    }

    // 4. Print the final list
    struct Node *temp = head;
    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");

    return 0;
}