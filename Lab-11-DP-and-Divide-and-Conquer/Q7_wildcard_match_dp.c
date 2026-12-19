// Wildcard Matching

// I'll explain the code as we go

#include <stdio.h>
#include <string.h>

#define MAXN 105

char str[MAXN], pattern[MAXN];
int dp[MAXN][MAXN];
/* dp[i][j] indicates whether the first i characters of the string s(say) match the first j characters
 of the pattern p(say) */

int main()
{
    // 1) input parameters
    int N, M; // length of str and pattern
    scanf("%d %d", &N, &M);
    scanf("%s", str);
    scanf("%s", pattern);

    // 2) dp[0][0] is set to 1 because an empty pattern matches an empty string
    dp[0][0] = 1;

    // 3) The loop to initialize the first row of the DP table, where only patterns made up of * can match an empty string.
    for (int i = 1; i <= M; i++)
    { // M cuz we only need pattern's 1st row
        dp[0][i] = (pattern[i - 1] == '*') ? dp[0][i - 1] : 0;
    }

    // 4) Fill the dp table
    for (int i = 1; i <= N; i++)
    {
        for (int j = 1; j <= M; j++)
        {
            /* If the current character in the pattern is *, it checks two scenarios: matching zero characters
             (left in the DP table) or one or more characters (above in the DP table). */

            if (pattern[j - 1] == '*')
            {
                /* '*' matches empty (dp[i][j-1]) or one-more chars (dp[i-1][j]) */
                dp[i][j] = dp[i][j - 1] || dp[i - 1][j];
            }

            /* If the character is ? or matches the corresponding character in the string, it carries over the
            match from the previous characters. */
            else if (pattern[j - 1] == '?' || str[i - 1] == pattern[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1];
            }
        }
    }

    printf("%s", (dp[N][M]) ? "YES" : "NO");

    return 0;
}