#include <stdio.h>
#include <stdlib.h>

// Bubble sort
void sortGroup(int *arr, int start, int end)
{
    int size = end - start;
    for (int i = 0; i < size - 1; i++)
    {
        // Start 'j' from 'start', not 0
        // Stop 'j' before the sorted portion at the end of this group
        // IMPORTANT FIX: It should start from start index and end at end-i-1
        for (int j = start; j < end - i - 1; j++)
        {
            if (arr[j + 1] < arr[j])
            {
                // then swap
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
    {
        scanf("%d", &arr[i]);
    }

    // Process groups
    int current_idx = 0;
    int group_size = 1; // first group has size 1

    while (current_idx < N)
    {
        int next_idx = current_idx + group_size;

        // If we run out of elements stop at N
        if (next_idx > N)
            next_idx = N;

        // Sort this group
        sortGroup(arr, current_idx, next_idx);

        // update current_idx and group_size
        current_idx = next_idx;
        group_size++;
    }

    // Print array elements
    printf("\n");
    for (int i = 0; i < N; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}