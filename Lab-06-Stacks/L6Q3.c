// Largest Rectangle in Histogram

#include <stdio.h>
#include <stdlib.h>

// Stack
int stack[100000];
int top_idx = -1;

// All stack functions
void push(int val) { stack[++top_idx] = val; }
void pop() { top_idx--; }
int top() { return stack[top_idx]; }
int isEmpty() { return top_idx == -1; }

// Main function

int main()
{
    int N;
    scanf("%d", &N);

    long long *heights = (long long *)malloc(N * sizeof(long long));
    for (int i = 0; i < N; i++)
        scanf("%lld", &heights[i]);

    // Height of Nth tower is 0, so stop loop here
    heights[N] = 0;

    long long maxArea = 0;

    for (int i = 0; i < N; i++)
    {
        // While current height is less than top of stack, we can calculate area for the tower at top of stack.
        while (!isEmpty() && heights[i] < heights[top()])
        {
            int height = heights[top()];
            pop();

            // width is the distance between current index and index of new top of stack after popping, minus 1 (to exclude the popped tower itself)
            int width;
            if (isEmpty())
            {
                width = i; // If stack is empty, width is just the current index
            }
            else
            {
                width = i - top() - 1;
            }

            // calculate area and update maxArea
            long long curr_area = (long long)height * width;
            if (curr_area > maxArea)
            {
                maxArea = curr_area;
            }
        }
        push(i);
        // push back current index to stack, as it may be the left boundary for future towers
    }

    printf("%lld\n", maxArea);

    return 0;
}