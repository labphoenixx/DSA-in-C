// String Decoder:

// massive shortcut for you: Use a single character stack. Instead of juggling numbers and strings separately,
// just push everything onto one giant character stack until you see a closing bracket ]

#include <stdio.h>

// 1. Stack setup:
#define MAX 100000
char stack[MAX];
int top_idx = -1;

// 2. Stack functions:
// same only
void push(char val) { stack[++top_idx] = val; }
char pop() { return stack[top_idx--]; }
char top() { return stack[top_idx]; }
int size() { return top_idx + 1; }
int isEmpty() { return top_idx == -1; }

// 3. Main function:
int main()
{
    int N;
    scanf("%d", &N);

    char str[MAX];
    scanf("%s", str);

    for (int i = 0; i < N; i++)
    {
        char c = str[i];

        // Rule 1: push everything except ']' onto the stack
        if (c != ']')
        {
            push(c);
        }

        else
        {
            // It means we've found a ']', so we need to decode the string inside the brackets and repeat it as needed.

            // STEP A: Extract all the letters inside the brackets until we hit the corresponding '['
            char temp[MAX];
            int temp_len = 0;
            // Thus keep popping until we hit the opening bracket
            while (!isEmpty() && top() != '[')
            {
                temp[temp_len++] = pop();
            }
            pop(); // Pop the '[' from the stack

            // STEP B: Extract the multiplier 'k'
            int k = 0;
            int base = 1;
            // Keep popping as long as top is a digit
            while (!isEmpty() && (top() >= '0' && top() <= '9'))
            {
                k += (pop() - '0') * base; // Convert char to int and add to k
                base *= 10;                // Move to the next digit place(like 123= 100 + 20 +3 so base value increases by 10 each time)
            }

            // STEP C: Push sequence back onto the stack 'k' times
            for (int rep = 0; rep < k; rep++)
            {
                // IMPORTANT:
                // TRICK: temp is currently reversed because we popped it.
                //  Loop backwards to push it in the correct order!
                for (int j = temp_len - 1; j >= 0; j--)
                {
                    push(temp[j]);
                }
            }
        }
    }

    // Add null terminator and print:
    stack[size()] = '\0';
    printf("%s\n", stack);

    return 0;
}
