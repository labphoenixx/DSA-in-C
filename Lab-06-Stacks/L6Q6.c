// The Maximum Valid Segment

// Instead of ( and ) it's better to use an anchor
// Check last for notes/explanation

#include <stdio.h>

// 1. Stack setup:
#define MAX 100000
int stack[MAX];
int top_idx = -1;

// 2. Stack functions:
void push(int val)
{
    stack[++top_idx] = val;
}

void pop()
{
    if (top_idx >= 0)
    {
        top_idx--;
    }
}
// peek:
int top()
{
    return stack[top_idx];
}

int isEmpty()
{
    return top_idx == -1;
}

// Main function:
int main()
{
    char str[MAX];
    scanf("%s", str);

    int max_len = 0;

    push(-1); // Push -1 as a base index for valid segments
    //"Anchor"

    for (int i = 0; str[i] != '\0'; i++)
    {

        // If I have an opening bracket, I push its index onto the stack
        if (str[i] == "(")
        {
            push(i);
        }

        else
        {
            // I have ")", so I pop from the stack
            pop();

            // If it's empty, then ')' is wrong(Dead end) so push it to be a new anchor.
            if (isEmpty())
            {
                push(i);
            }
            else
            {
                // It isn't empty so calculate curr_len and update max_len
                int curr_len = i - top();
                if (curr_len > max_len)
                {
                    max_len = curr_len;
                }
            }
        }
    }

    printf("%d\n", max_len);

    return 0;
}

// Explanation of concept is here:

/* 1. The Anchor (push(-1)): Before the loop even starts, push -1. This acts as your starting boundary.
If the first two characters are (), the length is index 1 - index (-1) = 2. It perfectly handles the math for you!

2. Open Brackets (: They just want to be matched. Always push(i) (their index).

3. Close Brackets ): They are the action triggers. Always pop() first to "match" an open bracket.

    ->Scenario A (Oops, dead end!): If you pop and the stack becomes empty, it means there was no ( to match this ).
     This ) is invalid. Push its index i so it becomes the new "Anchor" for the rest of the string.

    ->Scenario B (Success!): If the stack isn't empty, calculate your success: Length = i - top().
    Keep track of the biggest length you find. */