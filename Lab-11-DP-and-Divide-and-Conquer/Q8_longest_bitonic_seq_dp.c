// Longest Bitonic Subsequence

/* Key Concepts
To solve the problem of finding the longest bitonic subsequence, we will utilize two main concepts:

1) Longest Increasing Subsequence (LIS): This is a subsequence where each element is greater than the preceding one.
2) Longest Decreasing Subsequence (LDS): This is a subsequence where each element is less than the preceding one.

-> The key idea is to compute the LIS ending at each index and the LDS starting at each index. The final answer
will be the maximum value of lis[i] + lds[i] - 1 for all indices i, where the subtraction of 1 accounts for the
peak element being counted twice. */

#include <stdio.h>

#define MAXN 1005

int arr[MAXN], lis[MAXN], lds[MAXN];

int main()
{
    int N;
    scanf("%d", &N);

    // 1) input to array arr[]
    for (int i = 0; i < N; i++)
        scanf("%d", &arr[i]);

    /*2) LIS Calculation: For each element, we initialize lis[i] to 1 (the element itself). We then check all
    previous elements to see if they can form an increasing sequence with the current element. */
    /* LIS ending at i (strictly increasing from left) */
    for (int i = 0; i < N; i++)
    {
        lis[i] = 1;
        for (int j = 0; j < N; j++)
        {
            // as long as the ele of the array is before i(the ending index) and we have a possible longer subseq
            if (arr[j] < arr[i] && lis[j] + 1 > lis[i])
                lis[i] = lis[j] + 1;
            // update it to the longest subsequence that's increasing
        }
    }

    /* 3) LDS Calculation: Similarly, we calculate the longest decreasing subsequence by iterating from the
    end of the array to the beginning */
    /* Logic: LDS starting at i (strictly decreasing to right = LIS from right) */
    for (int i = N - 1; i >= 0; i--)
    {
        lds[i] = 1;
        /* As long as the element lies before our current index (ending index i) and we have a longer increasing
        subseq from the right that's gonna be our longest decreasing subseq from the left.  */
        // j starts at i+1 since you want the other half's lis that'll give lds
        for (int j = i + 1; j < N; j++)
        {
            if (arr[j] < arr[i] && lds[j] + 1 > lds[i])
                lds[i] = lds[j] + 1;
            // update if there's a longer subseq possible
        }
    }

    // 4) longest bitonic subsequence
    /* Final Calculation: We compute the maximum length of the bitonic subsequence by combining the results
    from lis[] and lds[]. */
    int result = 0;
    for (int i = 0; i < N; i++)
    {
        int val = lis[i] + lds[i] - 1;
        // since the peak ele is counted twice: it's the end of an increasing sequence n start of decreasing one
        result = (val > result) ? val : result;
    }

    printf("%d", result);

    return 0;
}