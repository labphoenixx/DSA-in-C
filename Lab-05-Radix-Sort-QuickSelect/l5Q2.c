// Maximum Subarray with Equal Difference

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int N;
    scanf("%d", &N);

    // Step 1: create array n read input
    int *arr = (int *)malloc(N * sizeof(int));
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &arr[i]);
    }

    // Handle too small arrays
    if (N < 2)
    {
        printf("1 1\n");
        free(arr);
        return 0;
    }

    // Step 2: Find longest subarray with equal difference
    int max_len = 2;
    int current_len = 2;
    int end_index = 1; // Index where best streak ends

    // Start from index 2 because we need to compare two gaps:
    // Gap 1: arr[i] - arr[i-1]
    // Gap 2: arr[i-1] - arr[i-2]
    for (int i = 2; i < N; i++)
    {
        if ((arr[i] - arr[i - 1]) == (arr[i - 1] - arr[i - 2]))
        {
            current_len++;
        }
        else
        {
            current_len = 2; // Reset length for new streak
        }

        if (current_len > max_len)
        {
            max_len = current_len;
            end_index = i; // Update end index of longest streak
        }
    }

    // Print
    // Note: 1 based indexing
    int start_idx = (end_index - max_len + 1) + 1;
    int end_idx = end_index + 1;
    printf("%d %d\n", start_idx, end_idx);

    free(arr);

    return 0;
}