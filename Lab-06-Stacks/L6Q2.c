#include <stdio.h>
#include <stdlib.h>

// Simple Stack implementation for indices
typedef struct
{
    int *data;
    int top;
} Stack;

void push(Stack *s, int val)
{
    s->data[++(s->top)] = val;
}

int pop(Stack *s)
{
    return s->data[(s->top)--];
}

int top(Stack *s)
{
    return s->data[s->top];
}

int isEmpty(Stack *s)
{
    return s->top == -1;
}

int main()
{
    int N;
    scanf("%d", &N);

    // int temps[N]
    // int results[N]

    int *temps = (int *)malloc(N * sizeof(int));
    int *result = calloc(N, sizeof(int)); // initialize to 0

    // Create my temp stack
    Stack s;
    s.data = temps;
    s.top = -1;

    for (int i = 0; i < N; i++)
    {
        scanf("%d", &temps[i]);
    }

    for (int i = 0; i < N; i++)
    {
        // WHile current temp is Hotter than top:
        while (!isEmpty(&s) && temps[i] > top(&s))
        {
            // We identify which day in the waiting room is being "satisfied" by today's heat.
            int prev = top(&s);

            // That day is no longer waiting, so we remove it from the stack.
            pop(&s);

            // The "wait time" is simply the current day's index (i) minus the day it was recorded (prev
            result[prev] = i - prev; // store the difference in indices
        }
        push(&s, i); // push current index onto stack

        // Essentially I'm saying: Join the waiting room from now on:
        // After checking if today's temperature "clears out" any colder days from the past, the current
        // day i always gets pushed onto the stack. It now waits for someone warmer than it to appear in a future
        // iteration of the for loop.
    }

    // Print the result
    for (int i = 0; i < N; i++)
    {
        printf("%d ", result[i]);
    }

    return 0;
}
