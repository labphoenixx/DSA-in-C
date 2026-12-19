// Optimised cuts

#include <stdio.h>
#include <limits.h>

#define MAXM 105

int cuts[MAXM];
long long dp[MAXM][MAXM];

int main()
{
    int N, M;
    // N: orginal size
    // M: num of times to cut
    scanf("%d %d", &N, &M);

    // setup
    // specify limits (sentinels)
    cuts[0] = 0;

    for (int i = 1; i <= M; i++)
        scanf("%d", &cuts[i]);

    cuts[M + 1] = N;

    // sort cuts array in asc order
    for (int i = 1; i <= M - 1; i++)
    {
        for (int j = 1; j <= M - i; j++)
        {
            if (cuts[j + 1] < cuts[j])
            {
                int temp = cuts[j + 1];
                cuts[j + 1] = cuts[j];
                cuts[j] = temp;
            }
        }
    }

    int size = M + 2; // include sentinels : i.e 0 n M+1

    // dp[i][j]: the minimum cost to perform all the cuts strictly between the indices i and j in the cuts array.
    for (int len = 2; len <= size; len++)
    {
        for (int i = 0; i + len < size; i++)
        {
            int j = i + len;
            dp[i][j] = LLONG_MAX;

            // k is part of the rod after i thus k>i
            // left part is: [i,k] : 0.........i...k...j...M
            // right part is:: [k,j] :
            for (int k = i + 1; k < j; k++)
            {
                // Cost = (Length of current piece) + (Cost to cut the left half) + (Cost to cut the right half)
                long long cost = (cuts[j] - cuts[i]) + dp[i][k] + dp[k][j];
                if (cost < dp[i][j])
                    dp[i][j] = cost;
            }
        }
    }
    printf("%lld", dp[0][M + 1]);

    return 0;
}