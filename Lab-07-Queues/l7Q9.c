#include <stdio.h>

// A large enough size for typical lab constraints
#define MAX_SIZE 100005

// ==========================================
// 1. Custom Queue Implementation (Array-based)
// ==========================================
int q[MAX_SIZE];
int q_front = 0;
int q_rear = 0;

void push_q(int x) { q[q_rear++] = x; }
void pop_q() { q_front++; }
int front_q() { return q[q_front]; }
int size_q() { return q_rear - q_front; }

// ==========================================
// 2. Custom Stack Implementation (Array-based)
// ==========================================
int s[MAX_SIZE];
int s_top = -1;

void push_s(int x) { s[++s_top] = x; }
void pop_s() { s_top--; }
int top_s() { return s[s_top]; }
int size_s() { return s_top + 1; }

// ==========================================
// 3. Main Logic
// ==========================================
int main()
{
    int n, k, val;
    if (scanf("%d %d", &n, &k) != 2)
        return 0;

    // Step 0: Read all elements into the Queue first (as required)
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &val);
        push_q(val);
    }

    // Step 1: Dequeue the first K elements and push them onto the Stack
    for (int i = 0; i < k; i++)
    {
        push_s(front_q());
        pop_q();
    }

    // Step 2: Pop elements from the Stack and enqueue them back into the Queue
    // (This reverses the K elements, but puts them at the back of the queue)
    while (size_s() > 0)
    {
        push_q(top_s());
        pop_s();
    }

    // Step 3: Dequeue the remaining (N - K) elements and enqueue them to the back
    // (This restores the original relative order of the unreversed elements)
    for (int i = 0; i < n - k; i++)
    {
        push_q(front_q());
        pop_q();
    }

    // Step 4: Print the modified queue
    while (size_q() > 0)
    {
        printf("%d ", front_q());
        pop_q();
    }
    printf("\n");

    return 0;
}