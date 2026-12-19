// Kth largest element

// Must use: Quick select algorithm
#include <stdio.h>
#include <stdlib.h>

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// PARTITION FUNCTION (Same as Quick Sort)
// It picks the last element as pivot and places it in its correct sorted position.
// All smaller elements go to left, all larger to right.

int partition(int *arr, int low, int high)
{
    int pivot = arr[high]; // We choose the last element as pivot
    int i = low - 1;       // Pointer for the smaller element

    for (int j = low; j < high; j++)
    {

        // If current element is <= the pivot then swap
        if (arr[j] <= pivot)
        {
            i++; // Increment index of smaller element
            swap(&arr[i], &arr[j]);
        }
    }

    // Place pivot in the correct position (right after the last smaller element)
    swap(&arr[i + 1], &arr[high]);
    return i + 1; // Return the partitioning index
}

// QUICK SELECT ALGORITHM
// Finds the element that would be at 'k_index' if the array was sorted.
int quick_Select(int *arr, int low, int high, int K_idx)
{
    // If it has only 1 element in the range, then that must be the answer
    if (low == high)
    {
        return arr[low];
    }

    if (low < high)
    {
        int pivot_idx = partition(arr, low, high);

        // Did we get lucky? is it our answer?
        if (pivot_idx == K_idx)
        {
            return arr[pivot_idx];
        }

        // If pivot index > K then our answer should be in the left interval
        else if (pivot_idx > K_idx)
        {
            return quick_Select(arr, low, pivot_idx - 1, K_idx);
        }

        // Or else, ours is in the right interval
        else
        {
            return quick_Select(arr, pivot_idx + 1, high, K_idx);
        }
    }

    return -1; // This should never be reached if K is valid
}

int main()
{
    int N, K;
    scanf("%d", &N);

    int *arr = (int *)malloc(N * sizeof(int));
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &arr[i]);
    }

    scanf("%d", &K);

    int ans = quick_Select(arr, 0, N - 1, N - K); // Kth largest is (N-K)th smallest in 0-based indexing

    if (ans != -1)
    {
        printf("\n%d\n", ans);
    }
    else
    {
        printf("\nInvalid K\n");
    }

    free(arr);
    return 0;
}