// Same DNA

/* Key Concepts
The problem at hand is a classic example of the Levenshtein distance, also known as the edit distance.
The key idea is to use a two-dimensional array (dp) to store the minimum number of operations needed to convert
substrings of SeqA into substrings of SeqB. The operations considered are:

1) Insertion: Adding a character to SeqA.
2) Deletion: Removing a character from SeqA.
3) Replacement: Changing a character in SeqA to match a character in SeqB.
The dynamic programming approach allows us to build up solutions to larger problems based on the solutions to
smaller subproblems.
*/

#include <stdio.h>
#include <string.h>

#define MAXN 1005

char seqA[MAXN], seqB[MAXN];
int dp[MAXN][MAXN];

/* dp[i][j] represents the minimum number of operations required to convert the first i characters of SeqA into
 the first j characters of SeqB */

// function to return the cheapest path: ie the path that's minimum among the 3
int min3(int x, int y, int z)
{
    return (x < y) ? ((x < z) ? x : z) : ((y < z) ? y : z);
}

int main()
{
    int N, M;
    scanf("%d %d", &N, &M);
    scanf("%s", seqA);
    scanf("%s", seqB);

    // Base cases: intialize the 0th row and column for empty strings cases
    // for example:
    /* First Loop (dp[i][0] = i):
    Imagine SeqB is completely empty (j = 0). If you have a string SeqA of length i,
    the only way to turn it into an empty string is to delete every single character.
    If SeqA has 3 characters, you need 3 deletions.

    Similarly for the second loop you have dp[0][j] = j;
     */
    // Also:
    /* Because we need to account for an empty string (0 characters), our DP table needs to be one size
    larger than our string lengths. This is why the table is indexed from 0 to N and 0 to M, and it's the core
    reason behind all the loop limits. */
    for (int i = 0; i <= N; i++)
        dp[i][0] = i;
    for (int j = 0; j <= M; j++)
        dp[0][j] = j;

    // The Main DP Loops (Filling the Table)
    for (int i = 1; i <= N; i++)
    {
        for (int j = 1; j <= M; j++)
        {
            // cost calculation: either a yes(1) or a no(0)
            int cost = (seqA[i - 1] != seqB[j - 1]);
            // Why i-1 and j-1?
            /* What I mean by that is:
            DP table is 1-indexed to account for the empty string.So when my dp table is looking at the ith
            character, it's actually looking 1 char behind i.e at the i-1 th char of the array/sequence.
            */
            dp[i][j] = min3(
                dp[i - 1][j] + 1,       // Delete from seqA
                dp[i][j - 1] + 1,       // Insert into seqA
                dp[i - 1][j - 1] + cost // replace or match
            );
            // check for exclusive explanation at the end (kinda like footnotes)
            //  **1
        }
    }

    printf("%d", dp[N][M]);

    return 0;
}

// Footnotes:
/*
**1)
Deletion (dp[i-1][j] + 1): Imagine we decide to delete the current character from SeqA. We add 1 for the cost
of deletion. Because we deleted it, we still need to match the remaining i-1 characters of SeqA against all j
characters of SeqB. We look up that past answer in dp[i-1][j].

Insertion (dp[i][j-1] + 1): Imagine we decide to insert a character into SeqA to perfectly match the current
character of SeqB. We add 1 for the cost of insertion. Since we successfully matched the j-th character of SeqB,
 we only need to worry about matching our i characters of SeqA against the remaining j-1 characters of SeqB. We
 look up that past answer in dp[i][j-1].

Replacement/Match (dp[i-1][j-1] + cost): Imagine we decide to align the two characters. We add the cost (which
is 0 if they naturally match, or 1 if we have to replace). Since both the i-th and j-th characters are now
handled, we just need to know the cost of matching the remaining i-1 characters of SeqA with the remaining j-1
characters of SeqB. We look up that past answer in dp[i-1][j-1].

The min3 function simply takes the cheapest of those three historical paths, and that becomes our new optimal
answer for dp[i][j].
*/
