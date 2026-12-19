// Cryptographic Subsequence Extraction

/* Key Concepts
The main idea behind the algorithm is to use a dynamic programming (DP) approach. We define a 2-D array dp[i][j] where:

1) i represents the length of the Source str considered whereas j is for the target str's len.
2) dp[i][j] will store "the number of distinct ways to form the Target string from the first i characters of the Source string." */

/* Dynamic Programming Transition:
1) If the characters at the current positions in the Source and Target strings match (src[i-1] == tgt[j-1]), we have two choices:

-> Use the matching character, which contributes dp[i-1][j-1] ways.
-> Skip the character in the Source string, contributing dp[i-1][j] ways. Thus, the formula becomes: [ dp[i][j] = dp[i-1][j-1] + dp[i-1][j] ]

2) If the characters do not match, we can only skip the character in the Source string: [ dp[i][j] = dp[i-1][j] ]

3) An empty Target can always be formed in one way (by deleting all characters), so we initialize dp[i][0] = 1 for all i.
 */

#include <stdio.h>
#include <string.h>

#define MAXN 105

long long dp[MAXN][MAXN];
char src[MAXN], targ[MAXN];

int main()
{
    int N, M;
    // N = source str length, M = target str length
    scanf("%d %d", &N, &M);
    scanf("%s", &src);
    scanf("%s", &targ);

    // initialize
    // Empty strings can be formed on 1 way
    for (int i = 0; i <= N; i++)
        dp[i][0] = 1;

    for (int i = 1; i <= N; i++)
    {
        for (int j = 1; j <= M; j++)
        {
            // Either it matches dp[i-1][j-1] or we skip it: dp[i-1][j]
            if (src[i - 1] == targ[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + dp[i - 1][j];

            else
                dp[i][j] = dp[i - 1][j];
            // skip it
        }
    }

    // continues till dp[N][M]
    printf("%lld", dp[N][M]);

    return 0;
}