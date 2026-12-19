// Maximizing the Minimum Distance Between Towers

/* I'm in luck cuz the input is sorted: " Each
tower is located at a distinct integer position, and these positions are provided in strictly
increasing order." */

#include <stdio.h>
#include <stdlib.h>

int can_place_towers(int towers[], int N, int K, int min_dist)
// Min_dist will be our mid element
{
    int count = 1; // Place 1st tower in 1st position
    int last_pos = towers[0];

    for (int i = 1; i < N; i++)
    {
        if ((towers[i] - last_pos) >= min_dist)
        {
            count++;
            last_pos = towers[i]; // Update last position of tower placed

            if (count == K)
            {
                return 1; // Successfully placed K towers with at least min_dist
            }
        }
    }

    return 0; // Could not place all K towers with min_dist
}

int main()
{
    int N, K;
    scanf("%d %d", &N, &K);

    int *towers = (int *)malloc(N * sizeof(int));

    // read input
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &towers[i]);
    }

    // Binary search for maximum minimum distance
    // It should be between 1 and the max possible distance (last tower - first tower)
    int low = 1;
    int high = towers[N - 1] - towers[0];
    int ans = 0;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (can_place_towers(towers, N, K, mid))
        {
            ans = mid;     // possible answer but can I do better?
            low = mid + 1; // Try for a bigger distance
        }
        else
        {
            // Welp, that didn't work, try smaller distance
            high = mid - 1; // Try for a smaller distance
        }
    }

    printf("\n%d\n", ans);

    free(towers);
    return 0;
}