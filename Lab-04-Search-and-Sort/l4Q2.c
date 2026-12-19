#include <stdio.h>
#include <stdlib.h>

// Custom sort: I'll use bubble sort implementation
void custom_sort(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                // swap'em
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main()
{
    int N;
    scanf("%d", &N);

    int *arr = (int *)malloc(N * sizeof(int));

    for (int i = 0; i < N; i++)
        scanf("%d", &arr[i]);

    // Zig zag sort starts:
    // Ima take 2 ptrs, front and rear
    // also, a flag to determine whether to take from front or rear
    int left = 0;       // front
    int right = N - 1;  // rear
    int from_front = 1; // 1 for front, 0 for rear
    int K = 1;          // Current group size

    while (left <= right)
    {
        // We check the condition specified in Q first:
        // 9. If the number of remaining elements is less than the current K, the final group will
        // simply consist of all leftover elements.

        int remaining_ele = right - left + 1;
        int current_group_size = (remaining_ele < K) ? remaining_ele : K;

        if (from_front)
        {
            // Sort from FRONT!
            custom_sort(&arr[left], current_group_size);
            left += current_group_size; // Move the front ptr
        }
        else
        {
            // Sort from rear end!
            custom_sort(&arr[right - current_group_size + 1], current_group_size);
            right -= current_group_size; // Move the rear ptr
        }

        // Toggle the flag
        from_front = !from_front;
        // increment group size too
        K++;
    }

    // Print array
    printf("\n");
    for (int i = 0; i < N; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
    // Free memory
    free(arr);
}