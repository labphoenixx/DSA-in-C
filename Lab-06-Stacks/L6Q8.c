// Read it later:

#include <stdio.h>

// --- 1. BASIC STACK SETUP (Required by guidelines) ---
#define MAX 100000
int stack[MAX];
int top_idx = -1;

void push(int x) { stack[++top_idx] = x; }
void pop()
{
    if (top_idx >= 0)
        top_idx--;
}
int top() { return stack[top_idx]; }
int isEmpty() { return top_idx == -1; }
int size() { return top_idx + 1; }

// --- 2. MAIN LOGIC ---
int main()
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    int seq1[MAX]; // Input sequence
    int seq2[MAX]; // Target sequence

    // Read both sequences using 0-based indexing
    for (int i = 0; i < n; i++)
        scanf("%d", &seq1[i]);
    for (int i = 0; i < n; i++)
        scanf("%d", &seq2[i]);

    // Action Buffer: Max moves is 2*N (N pushes + N pops)
    int moves[200000];
    int move_count = 0;

    int target_idx = 0; // Pointer to track where we are in seq2

    // Process Sequence 1 from left to right
    for (int i = 0; i < n; i++)
    {

        // Rule 1: Always push the incoming element
        push(seq1[i]);
        moves[move_count++] = 1; // Let 1 represent "Push"

        // Rule 2: Check if the top matches our current target.
        // If it does, keep popping until it doesn't!
        while (!isEmpty() && top() == seq2[target_idx])
        {
            pop();
            moves[move_count++] = 0; // Let 0 represent "Pop"
            target_idx++;            // Move to the next required target
        }
    }

    // Rule 3: The Final Verdict
    // If the stack is empty, we successfully matched everything!
    if (isEmpty())
    {
        for (int i = 0; i < move_count; i++)
        {
            if (moves[i] == 1)
            {
                printf("Push\n");
            }
            else
            {
                printf("Pop\n");
            }
        }
    }
    else
    {
        // If there are left-over elements in the stack, they are trapped
        // in the wrong order. The transformation is impossible.
        printf("Impossible\n");
    }

    return 0;
}