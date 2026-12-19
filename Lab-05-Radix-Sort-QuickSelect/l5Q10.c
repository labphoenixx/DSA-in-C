// Radix sort: least significant digit to most significant digit
/* The Algorithm 📝
Find the Maximum: We need to know the largest number (e.g., 802) to know how many digits we need to process (3 digits: 1s, 10s, 100s).

Loop through places: Start with exp = 1 (ones place), then exp = 10 (tens), exp = 100...

Apply Counting Sort: For every place value, use Counting Sort to arrange the numbers.

Why Counting Sort? Because we are only sorting digits 0-9, so it's extremely fast and stable. */

#include <stdio.h>
#include <stdlib.h>

// Helper functions
// Max element in the array
int getMax(int *arr, int N)
{
    int max = arr[0];
    for (int i = 0; i < N; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }
    return max;
}

// The Core: Counting Sort for a specific digit place (exp)
//  exp = 1 (ones place), exp = 10 (tens place), etc.
void count_sort(int *arr, int N, int exp)
{
    int *output = (int *)malloc(N * sizeof(int));
    int count[10] = {0}; // Count/frequency of digits 0-9

    // Count occurrences of each digit in the exp place
    for (int i = 0; i < N; i++)
    {
        int digit = (arr[i] / exp) % 10;
        count[digit]++;
    }

    // B. Transform count[] to store actual positions
    // This tells us exactly where each digit should end up in the output array.
    for (int i = 1; i < 10; i++)
    {
        count[i] += count[i - 1];
    }

    // C. Build the output array (Walk BACKWARDS for stability)
    for (int i = N - 1; i >= 0; i--)
    {
        int digit = (arr[i] / exp) % 10;

        // place number in correct spot
        output[count[digit] - 1] = arr[i];

        count[digit]--;
    }

    // D. Place it back in the original array
    for (int i = 0; i < N; i++)
    {
        arr[i] = output[i];
    }
}

// Radix sort algorithm
void radix_sort(int *arr, int N)
{
    int max = getMax(arr, N);

    // Do counting sort for every digit
    for (int exp = 1; max / exp > 0; exp *= 10)
    {
        count_sort(arr, N, exp);
    }
}

int main()
{
    int N;
    scanf("%d", &N);

    int *arr = (int *)malloc(N * sizeof(int));

    for (int i = 0; i < N; i++)
    {
        scanf("%d", &arr[i]);
    }

    radix_sort(arr, N);

    printf("\n");

    for (int i = 0; i < N; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}