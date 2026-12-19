// Implement queue using 2 stacks

#include <stdio.h>

// ==========================================
// PILLAR 1: The Basic Stack Machine
// ==========================================
#define MAX 100005

typedef struct
{
    int arr[MAX];
    int top;
} Stack;

// Standard stack operations
void push(Stack *s, int x) { s->arr[++(s->top)] = x; }
int pop(Stack *s) { return (s->top == -1) ? -1 : s->arr[(s->top)--]; }
int top(Stack *s) { return (s->top == -1) ? -1 : s->arr[s->top]; }
int isEmpty(Stack *s) { return s->top == -1; }

// ==========================================
// PILLAR 2: The Two-Cup Trick (Queue Logic)
// ==========================================
Stack s1, s2; // Global declaration saves passing pointers constantly

void enqueue(int x)
{
    push(&s1, x); // Always drop into S1
}

// The magic bridge: pours S1 into S2 only when S2 is empty
void transfer()
{
    if (isEmpty(&s2))
    {
        while (!isEmpty(&s1))
        {
            push(&s2, pop(&s1));
        }
    }
}

int dequeue()
{
    transfer();      // Ensure elements are ready in S2
    return pop(&s2); // Pop the oldest element
}

int peek()
{
    transfer();      // Ensure elements are ready in S2
    return top(&s2); // Look at the oldest element
}

// ==========================================
// PILLAR 3: The Exam Driver
// ==========================================
int main()
{
    // 1. Initialize our global stacks
    s1.top = -1;
    s2.top = -1;

    int T, type, x;
    scanf("%d", &T);

    // 2. Process the operations
    while (T--)
    {
        scanf("%d", &type);

        if (type == 1)
        {
            scanf("%d", &x);
            enqueue(x);
        }
        else if (type == 2)
        {
            printf("%d\n", dequeue());
        }
        else if (type == 3)
        {
            printf("%d\n", peek());
        }
    }
    return 0;
}