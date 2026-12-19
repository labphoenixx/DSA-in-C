// The Freelance Developer's Dilemma
#include <stdio.h>
#include <string.h>

#define MAXN 105
#define MAXH 10000005

long long dp[MAXH];

int main()
{
    int N, H;
    scanf("%d %d", &N, &H);

    int hours[MAXN];
    int payment[MAXN];

    for (int i = 0; i < N; i++)
        scanf("%d", &payment[i]);

    for (int i = 0; i < N; i++)
        scanf("%d", &hours[i]);

    // 0/1 Knapsack Dynamic Programming approach

    // initialize
    // memset(dp, 0, sizeof(dp));
    // why? cuz any variable or array declared globally (outside of main) is automatically initialized to 0.

    for (int i = 0; i < N; i++)
    {
        // traverse time backwards to check if it's better/feasible and avoid the same project twice
        for (int h = H; h >= hours[i]; h--)
        {
            long long projVal = dp[h - hours[i]] + payment[i];
            if (projVal > dp[h])
                dp[h] = projVal;
        }
    }

    printf("%lld", dp[H]);

    return 0;
}