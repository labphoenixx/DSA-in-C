// The corrupted transmission (extract valid substring)

// Key concept
/* f a character in a string appears fewer than K times, it is mathematically impossible for that
character to be part of the final valid substring. It acts like "poison". thus, the bond must be severed. */

#include <stdio.h>
#include <string.h>
#define MAXN 10005

char s[MAXN];

// create a recursive function to find the longest string
int longest(int low, int high, int K)
{
    if (high - low + 1 < K)
        return 0;

    // cuz it's shorter than the length we need

    // calcualte freq of each char
    char freq[26] = {0};
    for (int i = low; i <= high; i++)
        freq[s[i] - 'a'] += 1;

    for (int i = low; i <= high; i++)
    {
        if (freq[s[i] - 'a'] < K)
        { // our poison
            int left = longest(low, i - 1, K);
            // skip poison i
            int right = longest(i + 1, high, K);
            // return the larger of the 2 values
            return (left > right) ? left : right;
        }
    }

    /* All characters appear at least K times: entire segment is valid */
    return high - low + 1;
}

int main()
{
    int N, K;
    scanf("%d %d", &N, &K);
    scanf("%s", s);

    printf("%d", longest(0, N - 1, K));

    return 0;
}