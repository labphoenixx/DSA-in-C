#include <stdio.h>
#include <stdlib.h>

// Helper function (to calculate hours)
// X is speed
// N is the number of piles
long long calcHours(int *piles, int n, int speed)
{
    long long total_hours = 0;
    for (int i = 0; i < n; i++)
    {
        // ceiling division of piles[i]/speed
        total_hours += (piles[i] + speed - 1) / speed;
        // trick: ceil(a/b) = (a + b -1)/b for positive int
    }
    return total_hours;
}

// Binary search to find min speed
int minEatingSpeed(int *piles, int N, int H)
{
    // N and H are inputs given by the user
    // Find max value first
    int Max = piles[0];
    for (int i = 1; i < N; i++)
    {
        if (piles[i] > Max)
        {
            Max = piles[i];
        }
    }

    // now, we have the max element
    int low = 1;
    int high = Max;
    int ans = Max; // Considering the worst case scenario where the student eats at max speed

    // Binary search
    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        // Check if speed allows us to finish within H
        if (calcHours(piles, N, mid) <= H)
        {
            // Thus the answer could be mid or anything lesser than mid
            ans = mid;
            high = mid - 1;
        }
        else
        {
            // mid speed isn't enough
            low = mid + 1;
        }
    }

    return ans;
}

int main()
{
    int N, H;
    scanf("%d %d", &N, &H);

    int *piles = (int *)malloc(N * sizeof(int));

    for (int i = 0; i < N; i++)
    {
        scanf("%d", &piles[i]);
    }

    int minSpeed = minEatingSpeed(piles, N, H);
    printf("\n%d\n", minSpeed);

    free(piles);
    return 0;
}