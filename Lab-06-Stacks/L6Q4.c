// The Peak Tracker (Min-Stack)

#include <stdio.h>
#include <stdlib.h>

// 1) -------------------STACK setup------------------------
#define MAX 100000
int stack[MAX];
int min_stack[MAX];
int top_idx = -1;
int min_top_idx = -1;

/* Idea:
    The trick is to use two stacks:

    1. Main Stack: Keeps track of all your normal elements.
    2. Min Stack: Only keeps track of the "new minimums" as they arrive.

*/

// 2) ------------All STACK Functions----------------------
int isEmpty()
{
    return top_idx == -1;
}

void push(int x)
{
    // 1. Always push to main stack
    stack[++top_idx] = x;

    // 2. Push to min stack if a)it's empty or b) new ele is smaller than current minimum
    if (min_top_idx == -1 || x <= min_stack[min_top_idx])
    {
        min_stack[++min_top_idx] = x;
    }
}

void pop()
{
    // 1. Pop from main stack
    // But if empty:
    if (isEmpty())
    {
        printf("Stack Empty\n");
        return;
    }

    // else pop normally:
    int popped_val = stack[top_idx--];

    // Deletion should be concurrent(DBMS T_T), therefore:
    // 2. If popped value is the current minimum, pop from min stack as well
    if (popped_val == min_stack[min_top_idx])
    {
        min_top_idx--;
    }

    // Display popped value:
    printf("Popped: %d\n", popped_val);
}

int getMin()
{
    // We stored it in our min stack!!!
    if (min_top_idx == -1)
    {
        printf("Stack Empty\n");
    }
    else
    {
        printf("Minimum: %d\n", min_stack[min_top_idx]);
    }
}

int peek()
{
    if (isEmpty())
    {
        printf("Stack Empty\n");
    }
    else
    {
        printf("Top: %d\n", stack[top_idx]);
    }
}

// Main implementation
int main()
{
    int N;
    scanf("%d", &N);

    // We have num of iterations, thus, FOR loop
    for (int i = 0; i < N; i++)
    {
        int op;
        scanf("%d", &op);

        if (op == 1)
        {
            int x;
            scanf("%d", &x);
            push(x);
        }
        else if (op == 2)
        {
            pop();
        }
        else if (op == 3)
        {
            getMin();
        }
        else if (op == 4)
        {
            peek();
        }
    }
    return 0;
}