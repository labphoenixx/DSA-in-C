// Bitwise Strength Sort
// Idea 1: <Warning: yap incoming>
/* I thought of using a bucket wise sort
    it's gonna be from 1 to 255 so I have 8 buckets (since 8 1s can represent 255)

    I arrange them based on the strength of ones in binary and then sort every bucket using the normal
    sort (since we have to sort based on value if strength is same)

    But, I'm concerned abt the implementation of the bucket sort and the time complexity of it.
    I'll try it.
*/

// I like this idea, I'm going with it
// Time complexity avg case should be O(N) and space complexity is O(N)

#include <stdio.h>
#include <stdlib.h>

// Helper functions
// 1) count # of 1s and get strength
// 2) sort each bucket based on numerical value

int get_Strength(int n)
{
    // I'm 100% sure I won't remember the bitwise shift operation so I'll just use MPI ka method to
    // convert to binary
    int count = 0;
    while (n > 0)
    {
        if (n % 2 == 1)
            count++;
        n /= 2;
    }

    return count;
}

void sort_Bucket(int *bucket_ele, int size)
{
    // Bubble sort: cuz I love it
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (bucket_ele[j] < bucket_ele[j + 1])
            // larger value first!
            {
                // Swap!
                int temp = bucket_ele[j];
                bucket_ele[j] = bucket_ele[j + 1];
                bucket_ele[j + 1] = temp;
            }
        }
    }
}

int main()
{
    int N;
    scanf("%d", &N);

    int **buckets = malloc(8 * sizeof(int));
    for (int i = 0; i < 8; i++)
    {
        buckets[i] = malloc(N * sizeof(int)); // Max size of each bucket is N (worst case)
        // All in 1 bucket
    }

    int count_bucket[8] = {0};

    // input array
    for (int i = 0; i < N; i++)
    {
        int val;
        scanf("%d", &val);

        int s = get_Strength(val);
        buckets[s][count_bucket[s]] = val;
        count_bucket[s]++;
    }

    // Sort each bucket
    for (int s = 7; s >= 0; s--)
    {
        // Highest strength first
        if (count_bucket[s] > 0)
        {
            sort_Bucket(buckets[s], count_bucket[s]);
        }

        // Parallely print it too
        for (int i = 0; i < count_bucket[s]; i++)
        {
            printf("%d ", buckets[s][i]);
        }
    }

    printf("\n");

    return 0;
}