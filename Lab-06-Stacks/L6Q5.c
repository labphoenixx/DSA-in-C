// The Linear Expression Evaluator

// Algorithm boils down to: "If it's a number, push it. If it's an operator, pop two numbers, do the math, and push the result back."

#include <stdio.h>
#include <stdlib.h>

// Stack array:
double stack[1000];
int top_idx = -1;

// Stack functions:

void push(double val)
{
    stack[++top_idx] = val;
}

double pop()
{
    return stack[top_idx--];
}

// Main function:
int main()
{
    // Store string in an array str
    char str[1000];
    scanf("%s", str);

    // loop till end character ain't found in the string
    for (int i = 0; str[i] != '\0'; i++)
    {
        char ch = str[i];

        // Case 1: If it's a digit, convert it to a number and push it onto the stack
        //  Trick: Subtract '0' to convert a character to its integer value
        if (ch >= 0 && ch <= 9)
        {
            push((double)(ch - '0'));
        }

        // Case 2: if it's an operator:
        // The first value popped is the right operand, and the second value popped is the left operand.
        else
        {
            if (top_idx < 1)
            {
                printf("Invalid Expression");
                return 0;
            }

            double right = pop();
            double left = pop();

            if (ch == '+')
            {
                push(left + right);
            }
            else if (ch == '-')
            {
                push(left - right);
            }
            else if (ch == '*')
            {
                push(left * right);
            }
            else if (ch == '/')
            {
                if (right == 0.0)
                {
                    printf("Invalid Expression\n");
                    return 0;
                }
                push(left / right);
            }
        }
    }

    // If only 1 value is left in the stack, that's our result. Otherwise, the expression was invalid.
    if (top_idx == 0)
    {
        printf("Result: %.2f\n", stack[top_idx]);
    }
    else
    {
        printf("Invalid Expression\n");
    }

    return 0;
}