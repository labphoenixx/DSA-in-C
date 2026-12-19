// Longest palindromic subsequence
/*
Explanation of the Code:

1) Input Handling: The program starts by reading the integer N (length of the string) and the string S itself.
2) Reversing the String: A loop constructs the reversed string r by iterating from the end of s to the beginning.
3) Dynamic Programming Table: A 2D array dp is initialized to store the lengths of the longest common subsequences. The outer loops iterate through each character of the original and reversed strings.
4) Filling the DP Table: If the characters match, we increment the count from the previous indices. If they don’t match, we take the maximum value from either ignoring the current character of s or r.
5) Output: Finally, the length of the longest palindromic subsequence is printed, which is found at dp[N][N].

*/

#include <stdio.h>
#include <string.h>

#define MAXN 105

char str[MAXN], rev[MAXN];
int dp[MAXN][MAXN];

int main()
{
    int N;
    scanf("%d", &N);

    scanf("%s", str);

    // reverse the string
    for (int i = 0; i < N; i++)
        rev[i] = str[N - i - 1];

    // compare strings
    // 1st one's always gonna satisfy so start from 2nd
    for (int i = 1; i <= N; i++)
    {
        for (int j = 1; j <= N; j++)
        {
            // If reverse and normal are the same then increase count by 1
            if (str[i - 1] == rev[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else
            {
                // pick greater of the 2 adjacent ele
                dp[i][j] = (dp[i - 1][j] > dp[i][j - 1]) ? dp[i - 1][j] : dp[i][j - 1];
            }
        }
    }

    printf("%d", dp[N][N]);
    return 0;
}