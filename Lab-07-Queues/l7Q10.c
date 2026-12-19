#include <stdio.h>

#define MAX_SIZE 100005

// 1. Unified 2D Queue System
// q[0] is the Enter Queue, q[1] is the Exit Queue
int q[2][MAX_SIZE];
int q_front[2] = {0, 0};
int q_rear[2] = {0, 0};

void push(int dir, int val) { q[dir][q_rear[dir]++] = val; }
void pop(int dir) { q_front[dir]++; }
int front(int dir) { return q[dir][q_front[dir]]; }
int size(int dir) { return q_rear[dir] - q_front[dir]; }

// 2. Main Simulation Logic
int main()
{
    int arr_time[MAX_SIZE];
    int dir[MAX_SIZE];
    int ans[MAX_SIZE];
    int n = 0;

    // Read arrival times until a newline is encountered
    while (scanf("%d", &arr_time[n]) == 1)
    {
        n++;
        if (getchar() == '\n')
            break;
    }

    // Read directions
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &dir[i]);
    }

    int current_time = 0;
    int last_used_time = -2; // Start far in the past so Momentum Rule fails initially
    int last_dir = -1;

    int processed = 0;
    int i = 0; // Tracks the person's index in the input array

    while (processed < n)
    {
        // Step 1: Add all people who have arrived by 'current_time' into their queues
        while (i < n && arr_time[i] <= current_time)
        {
            push(dir[i], i);
            i++;
        }

        // Step 2: Fast-forward time if both queues are empty
        if (size(0) == 0 && size(1) == 0)
        {
            if (i < n)
                current_time = arr_time[i];
            continue; // Go back to the top of the loop to queue them
        }

        // Step 3: Decide who goes based on Priority Rules
        int go_dir = -1;

        if (size(0) > 0 && size(1) > 0)
        {
            // Both waiting: Check Momentum Rule
            if (current_time == last_used_time + 1)
            {
                go_dir = last_dir;
            }
            else
            {
                go_dir = 1; // Idle Rule: Exit (1) gets priority
            }
        }
        else if (size(0) > 0)
        {
            go_dir = 0; // Solitary Rule
        }
        else
        {
            go_dir = 1; // Solitary Rule
        }

        // Step 4: Process the chosen person
        int person_idx = front(go_dir);
        pop(go_dir);

        ans[person_idx] = current_time;

        // Step 5: Update state variables
        last_used_time = current_time;
        last_dir = go_dir;

        current_time++;
        processed++;
    }

    // Print the output times
    for (int j = 0; j < n; j++)
    {
        printf("%d ", ans[j]);
    }
    printf("\n");

    return 0;
}