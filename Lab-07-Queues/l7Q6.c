#include <stdio.h>

// 1. Custom Circular Queue Implementation
// MAX_Q needs to be just larger than N. 1000 is very safe.
#define MAX_Q 1000

int q[MAX_Q];
int q_front = 0;
int q_rear = 0;
int q_size = 0;

void push(int x)
{
    q[q_rear] = x;
    q_rear = (q_rear + 1) % MAX_Q; // Modulo allows wrap-around
    q_size++;
}

void pop()
{
    if (q_size > 0)
    {
        q_front = (q_front + 1) % MAX_Q;
        q_size--;
    }
}

int front()
{
    return q[q_front];
}

int size()
{
    return q_size;
}

// 2. Main Logic
int main()
{
    int n, k;
    scanf("%d %d", &n, &k);

    int tickets[105]; // Assuming N is small based on typical lab constraints

    // Read ticket counts and initialize the queue with person indices
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &tickets[i]);
        push(i); // Push index 0, 1, 2... into the queue
    }

    int time = 0;

    // Simulate the line
    while (size() > 0)
    {
        int curr = front(); // Get the index of the person at the front
        pop();              // Remove them from the front of the line

        // 1. The person buys a ticket
        tickets[curr]--;
        time++;

        // 2. Check if this is the target person 'K' AND they are finished
        if (tickets[curr] == 0 && curr == k)
        {
            printf("%d\n", time);
            return 0; // We found the answer, exit the program
        }

        // 3. If they still need more tickets, they go to the back of the line
        if (tickets[curr] > 0)
        {
            push(curr);
        }
    }

    return 0;
}