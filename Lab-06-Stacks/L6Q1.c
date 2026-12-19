// Ima use the array implementation of the stack here

// The Stock Market Analysis (Stock Span)
#include <stdio.h>
#include <stdlib.h>

// 1.STACK Implementation
typedef struct
{
    int *arr;
    int top_idx;
} Stack;

// Functions:
void push(Stack *s, int val)
{
    s->arr[++(s->top_idx)] = val;
}

void pop(Stack *s)
{
    if (s->top_idx >= 0)
    {
        s->top_idx--;
    }
}

int top(Stack *s)
{
    return s->arr[s->top_idx];
}

int size(Stack *s)
{
    return s->top_idx + 1;
    // since 0 based indexing
}

// Helper function:
int isEmpty(Stack *s)
{
    return s->top_idx == -1;
}

// Main function:
int main()
{
    int N;

    scanf("%d", &N);

    // Initialize prices and span array
    // prices-> array
    // span->stack

    int *prices = (int *)malloc(N * sizeof(int));
    int *span = (int *)malloc(N * sizeof(int));

    Stack s;
    s.arr = span;
    s.top_idx = -1;

    // input prices
    for (int i = 0; i < N; i++)
        scanf("%d", &prices[i]);

    // The for loop!
    for (int i = 0; i < N; i++)
    {
        // I didn't understand what the question asked until Gemini clarified:

        // Step A: Pop elements while stack isn't empty AND current price
        //  is greater than or equal to the price at the index on top of stack

        // In terms of the Question words:
        /* Span of the stock's price on a given day is defined as the maximum number of
consecutive days just before the given day, for which the price of the stock on the current day is
less than or equal to its price on the given day. */
        while (!isEmpty(&s) && prices[top(&s)] <= prices[i])
        {
            pop(&s);
        }

        // Important: If stack is empty, then price on current day is greater than all elements to the left of it
        if (isEmpty(&s))
        {
            span[i] = i + 1;
        }
        else
        {
            span[i] = i - top(&s);
        }

        push(&s, i);
    }

    // print results
    for (int i = 0; i < N; i++)
    {
        printf("%d ", span[i]);
    }
    printf("\n");

    // free memory
    free(prices);
    free(span);
    free(s.arr);

    return 0;
}