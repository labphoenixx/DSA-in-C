#include <stdio.h>

// 1. Custom Queue Implementation
// Since we loop up to 2*N, a larger array size is safe.
// Assuming N can be up to 10^5 in typical DSA problems.
#define MAX_Q 200005

int q[MAX_Q];
int q_front = 0;
int q_rear = 0;

void push(int x)
{
    q[q_rear++] = x;
}

void pop()
{
    q_front++;
}

int front()
{
    return q[q_front];
}

int size()
{
    return q_rear - q_front;
}

// 2. Main Logic
int main()
{
    int n;
    // Read number of stations
    if (scanf("%d", &n) != 1)
        return 0;

    int gas[MAX_Q];
    int dist[MAX_Q];

    // Read Gas values
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &gas[i]);
    }

    // Read Distance values
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &dist[i]);
    }

    long long curr_gas = 0;

    // Loop up to 2 * N to simulate the "circular" nature easily
    for (int i = 0; i < 2 * n; i++)
    {
        int idx = i % n; // The modulo operator gives us 0,1,2.. 0,1,2..

        // Add the current station to our tour (Queue)
        push(idx);

        // Update our current gas balance
        curr_gas += gas[idx] - dist[idx];

        // If our tank goes negative, the current tour is invalid.
        // We must drop stations from the front of the tour until it's valid again.
        while (curr_gas < 0 && size() > 0)
        {
            int f = front();
            pop();
            // Remove the net gas of the station we just dropped from the front
            curr_gas -= (gas[f] - dist[f]);
        }

        // If the tour length equals N, we successfully made a full circle!
        if (size() == n)
        {
            printf("%d\n", front());
            return 0;
        }
    }

    // If we finished the 2*N loop without hitting size == n, it's impossible.
    printf("-1\n");

    return 0;
}