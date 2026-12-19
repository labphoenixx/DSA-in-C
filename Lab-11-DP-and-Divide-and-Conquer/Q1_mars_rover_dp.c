#include <stdio.h>
#include <string.h>

#define MAXN 105

long long dp[MAXN][MAXN];

int main()
{
    int M, N;
    scanf("%d %d", &M, &N);

    long long grid[MAXN][MAXN];

    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            scanf("%d", &grid[i][j]);

    // Base case
    dp[0][0] = 1;
    // since there's only 1 way in to have end as 0 when start is 0

    // Now fill 1st elements of all rows
    for (int i = 1; i < M; i++)
    {
        dp[i][0] = (grid[i][0] == 0) ? dp[i - 1][0] : 0;
    }

    // Now fill all columns' first elements (i.e the first row)
    for (int i = 1; i < N; i++)
    {
        dp[0][i] = (grid[0][i] == 0) ? dp[0][i - 1] : 0;
    }

    // Now fill it by considering dp[i-1][j] and dp[i][j-1]
    for (int i = 1; i < M; i++)
    { // starts with 1 cuz 0's already filled
        for (int j = 1; j < N; j++)
        {
            if (grid[i][j] == 0)
            {
                // if you can pass increase the possibility
                dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
            }
        }
    }

    printf("%lld", dp[M - 1][N - 1]);

    return 0;
}