//forgot to push my version of the file so this is temporary

#include <stdio.h>
#include <stdlib.h>

// Helper function to sort a specific part of the array
void sortGroup(int *arr, int start, int end)
{
    int size = end - start; 
    
    // Bubble Sort logic applied to the range [start, end)
    for (int i = 0; i < size - 1; i++)
    {
        // FIX: Start 'j' from 'start', not 0
        // Stop 'j' before the sorted portion at the end of this group
        for (int j = start; j < end - i - 1; j++)
        {
            if (arr[j] > arr[j + 1]) // Sort Ascending
            {
                // Swap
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
    // Check if input is valid to avoid crashes
    if (scanf("%d", &N) != 1) return 0;

    int *arr = (int *)malloc(N * sizeof(int));

    for (int i = 0; i < N; i++)
    {
        scanf("%d", &arr[i]);
    }

    // Process groups
    int current_idx = 0;
    int group_size = 1; // 1st group has size 1

    while (current_idx < N)
    {
        int next_idx = current_idx + group_size;

        // If we run out of elements, just stop at N (take whatever is left)
        if (next_idx > N)
            next_idx = N;

        // Sort this group
        sortGroup(arr, current_idx, next_idx);

        // Update for next group
        current_idx = next_idx;
        group_size++;
    }

    // Print array elements
    // printf("\n"); // (Optional: Remove newline for strict output matching)
    for (int i = 0; i < N; i++)
    {
        printf("%d", arr[i]);
        if (i < N - 1) printf(" "); // Ensure space separation
    }
    printf("\n");

    free(arr); // Good practice to free memory
    return 0;
}

