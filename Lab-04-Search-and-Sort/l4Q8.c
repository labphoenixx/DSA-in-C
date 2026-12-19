#include <stdio.h>
#include <stdlib.h>

// Helper function: Find if it's possible to complete the painting withing the time limit with K painters
int isPossible(int *boards, int N, int K, int time_limit)
{
    int painters_needed = 1; // start with at least 1
    int current_time = 0;

    for (int i = 0; i < N; i++)
    {

        // If a single board is bigger than time_limit then lite only. It's not possible.
        if (boards[i] > time_limit)
            return 0;

        if (current_time + boards[i] <= time_limit)
        {
            // We can paint this board with current painter
            current_time += boards[i];
        }
        else
        {
            // We need a new painter for this board since current painter is full
            painters_needed++;
            current_time = boards[i]; // Start counting time for new painter
        }
    }

    return (painters_needed <= K); // If we can paint with K or less painters, it's possible
}

int main()
{
    int N, K;
    scanf("%d %d", &N, &K);

    int *boards = (int *)malloc(N * sizeof(int));
    int maxVal = 0;     // Max val in boards; gonna be our low!
    int total_time = 0; // Total time to paint all boards; gonna be our high!

    for (int i = 0; i < N; i++)
    {
        if (boards[i] > maxVal)
            maxVal = boards[i];
        total_time += boards[i];
    }

    // We have low n high now:
    int low = maxVal;
    int high = total_time;
    int ans = total_time; // Initialize ans to high (worst case)

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (isPossible(boards, N, K, mid))
        {
            // Try to minimize the time limit
            ans = mid;      // one possible value but can there be any smaller value?
            high = mid - 1; // Try smaller time limit
        }
        else
        {
            low = mid + 1; // We need more time, try bigger time limit
        }
    }

    // We have answer now :)
    printf("\n%d\n", ans);

    return 0;
}