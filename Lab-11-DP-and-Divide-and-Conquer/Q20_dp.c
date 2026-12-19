#include <stdio.h>

#define MAXN 505
#define INF 1000000000000000LL // A very large number to represent infinity without overflowing

int piles[MAXN];
int prefix_sum[MAXN];
long long dp[MAXN][MAXN];

long long min(long long a, long long b)
{
    return (a < b) ? a : b;
}

int main()
{
    int N, K;
    scanf("%d %d", &N, &K);

    // 1. Read input and build Prefix Sum array for quick cost calculations
    for (int i = 1; i <= N; i++)
    {
        scanf("%d", &piles[i]);
        prefix_sum[i] = prefix_sum[i - 1] + piles[i];
    }

    // 2. The Feasibility Check
    // Every merge removes exactly (K - 1) piles. To go from N piles to 1 pile,
    // the total number of piles we remove (N - 1) must be a multiple of (K - 1).
    if ((N - 1) % (K - 1) != 0)
    {
        printf("-1\n");
        return 0;
    }

    // 3. Initialize the DP table
    for (int i = 1; i <= N; i++)
    {
        for (int j = 1; j <= N; j++)
        {
            if (i == j)
            {
                dp[i][j] = 0; // Cost to merge a single pile into itself is 0
            }
            else
            {
                dp[i][j] = INF;
            }
        }
    }

    // 4. Interval DP: length goes from K up to N
    for (int len = K; len <= N; len++)
    {
        for (int i = 1; i + len - 1 <= N; i++)
        {
            int j = i + len - 1;

            // Step A: Find the best split point.
            // We jump k by (K - 1) to ensure the left piece can always be squashed into exactly 1 pile.
            for (int k = i; k < j; k += (K - 1))
            {
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j]);
            }

            // Step B: The Final Merge
            // If this entire interval can be squashed into exactly 1 pile,
            // we must add the physical cost of picking up all these stones.
            if ((len - 1) % (K - 1) == 0)
            {
                long long cost_of_segment = prefix_sum[j] - prefix_sum[i - 1];
                dp[i][j] += cost_of_segment;
            }
        }
    }

    // 5. Print the result for merging the entire sequence from 1 to N
    printf("%lld\n", dp[1][N]);

    return 0;
}