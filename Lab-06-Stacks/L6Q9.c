// The Minimalist Subarray Range

// Similar to Q3
/* To solve this efficiently, we use the "Contribution Trick". Instead of trying to build every single subarray
(which would take too long), we look at each number and ask:
 "In how many subarrays are you the absolute minimum?" */

#include <stdio.h>

// 1. Stack setup:
#define MAX 100000
int stack[MAX];
int top_idx = -1;

// 2. Stack functions:
void push(int val) { stack[++top_idx] = val; }
void pop()
{
    if (top_idx >= 0)
        top_idx--;
}
int top() { return stack[top_idx]; }
int isEmpty() { return top_idx == -1; }
int size() { return top_idx + 1; }

// 3. Main function:
int main()
{
    int N;
    scanf("%d", &N);

    int arr[MAX];
    for (int i = 0; i < N; i++)
        scanf("%d", &arr[i]);

    long long total_sum = 0;

    // Phantom 0 trick: 0 acts as boundary and forces elements of stack to pop at the end, ensuring we account for all subarrays.
    // Thus, loo from 0 to N inclusive, and treat arr[N] as 0
    for (int i = 0; i <= N; i++)
    {
        int curr_val = (i == N) ? 0 : arr[i];

        // While current value is smaller than top of stack, we have found a "blocker" for the element at top of stack
        while (!isEmpty() && curr_val < arr[top()])
        {
            int popped_idx = top();
            pop();

            long long right_dist = i - popped_idx;                                          // Distance to the right blocker
            long long left_dist = (isEmpty()) ? (popped_idx - (-1)) : (popped_idx - top()); // Distance to the left blocker

            // Find area of influence and add to total sum
            total_sum += arr[popped_idx] * left_dist * right_dist;
        }
        push(i);
        // Push current index onto stack, as it may be a blocker for future elements to the right
    }

    printf("%lld\n", total_sum);

    return 0;
}

// Explanation:

/* Instead of generating all N*(N+1)/2 subarrays and finding the minimum of each (which is too slow and fails the O(N) requirement),
 we flip the problem upside down. We take a single number and ask: "For how many subarrays is THIS specific number the absolute minimum?"

 Let's break down exactly how the main loop calculates this, step by step.

 1. The Core Concept: Area of Influence (Left & Right Distances)
    Imagine an element at index idx. It will remain the smallest number in a subarray as long as we don't include a number smaller than
     it.

    Left Distance: How far left can we go before we hit a smaller number?
    Right Distance: How far right can we go before we hit a smaller number?

The total number of subarrays where this element is the minimum is simply:
Subarrays = Left\_Distance \times Right\_Distance
We multiply this by the element's value to get its total contribution to the final sum!

2. How the Stack Automates This
We use an increasing stack. This means we only push an index if its value is greater than the top of the stack.
Whenever we encounter a number that is smaller than the top of the stack, it acts as a blocker.
The number sitting on top of the stack can't stretch to the right anymore! I
ts "Area of Influence" has ended, so it's time to pop it and calculate its contribution.
Let's look at the while loop logic when a "blocker" arrives:
-> int popped_idx = top(); pop();
    We take the guy off the top. This is the element whose contribution we are calculating.
-> long long right_dist = i - popped_idx;
    The current index i is the blocker (the first smaller element to the right).
    So, the distance it stretched to the right is just i - popped_idx.
-> long long left_dist = isEmpty() ? ... : (popped_idx - top());
    Because we only kept smaller elements in the stack, the new element sitting at top() is guaranteed to be the first smaller element
     to the left! If the stack is empty, it means nothing to the left was smaller, so it stretches all the way to the beginning (index -1). */
