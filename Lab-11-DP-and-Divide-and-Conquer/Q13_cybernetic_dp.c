// The Cybernetic Bidding War

#include <stdio.h>

#define MAXN 1005

long long caches[MAXN];
long long dp[MAXN][MAXN];

int main()
{
    int N;
    scanf("%d", &N);

    for (int i = 0; i < N; i++)
        scanf("%lld", &caches[i]);

    // base case
    /* dp[i][j] represents the maximum score the current player can secure from the subarray
    caches[i] to caches[j]. */
    for (int i = 0; i < N; i++)
        dp[i][i] = caches[i];

    // Interval DP: solve from 2 to N
    for (int len = 2; len <= N; len++)
    {
        for (int i = 0; i <= N - len; i++)
        {
            int j = i + len - 1;

            // calculate current sum of remaining caches
            long long current_sum = 0;
            for (int k = i; k <= j; k++)
            {
                current_sum += caches[k];
            }

            // OPTION A: I pick the Left cache.
            // The opponent gets to play optimally on the rest [i+1..j].
            // My score = (Total available) - (What the opponent will take)
            long long pickLeft = current_sum - dp[i + 1][j];

            // OPTION B: I pick the Right cache.
            // The opponent gets to play optimally on the rest [i..j-1].
            long long pickRight = current_sum - dp[i][j - 1];

            dp[i][j] = (pickLeft > pickRight) ? pickLeft : pickRight;
        }
    }

    printf("%lld", dp[0][N - 1]);

    return 0;
}