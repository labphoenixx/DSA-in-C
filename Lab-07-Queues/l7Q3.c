#include <stdio.h>

// --- Simple Stack Implementation ---
int s[1000];
int top = -1;

void push(int val) { s[++top] = val; }
int pop() { return s[top--]; }

// --- Simple Queue Implementation ---
// Array is large because a linear queue's rear keeps growing
int q[10000];
int front = 0, rear = 0;

void enqueue(int val) { q[rear++] = val; }
int dequeue() { return q[front++]; }

// --- The Core Interleaving Logic ---
void interleaveQueue(int n)
{
    int half = n / 2;
    int i;

    // Step 1: Dequeue first half and push to Stack
    for (i = 0; i < half; i++)
        push(dequeue());

    // Step 2: Pop all stack elements and enqueue them back
    while (top != -1)
        enqueue(pop());

    // Step 3: Dequeue first half and enqueue them back
    for (i = 0; i < half; i++)
        enqueue(dequeue());

    // Step 4: Dequeue first half and push to Stack again
    for (i = 0; i < half; i++)
        push(dequeue());

    // Step 5: Interleave Stack and Queue elements
    while (top != -1)
    {
        enqueue(pop());     // Take 1 from the 1st half (Stack)
        enqueue(dequeue()); // Take 1 from the 2nd half (Queue)
    }
}

int main()
{
    int n, val, i;

    // Read input format (Line 1: N, Line 2: N elements)
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        scanf("%d", &val);
        enqueue(val);
    }

    // Process the queue
    interleaveQueue(n);

    // Print the modified queue
    while (front != rear)
    {
        printf("%d ", dequeue());
    }
    printf("\n");

    return 0;
}