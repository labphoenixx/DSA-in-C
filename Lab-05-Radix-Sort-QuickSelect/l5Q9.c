// The Zero-Sum triplets

/* The Strategy (Fix & Pinch):
Sort: You cannot easily find triplets without sorting first. It helps avoid duplicates and allows the "pinch" trick.
Fix: Loop through the array one by one. Let the current number be your "anchor" ($A$).
Pinch (Two Pointers):
Place a left pointer just after 'A'.
Place a right pointer at the very end.
Add them up: Sum = A + left + right.
Too Big? Move right (ptr) inward ($\leftarrow$).
Too Small? Move left (ptr) inward ($\rightarrow$).
Zero? Bingo!
    Print it, then move both pointers inward (and skip any duplicate numbers to avoid printing the same triplet twice). */

#include <stdio.h>
#include <stdlib.h>

// Custom sort
// Insertion sort (O(N^2) worst case, O(N) best case when already sorted)
void sort(int arr[], int N)
{
    for (int i = 1; i < N; i++)
    {
        int key = arr[i];
        int j = i - 1;

        // insertion step
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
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

    // Step 1: sort
    sort(arr, N);

    // step 2:The FIX step
    //  We stop at N-2 because we need at least 2 more numbers after i
    int found = 0; // Flag to check if we found at least one triplet for this anchor

    for (int i = 0; i < N - 2; i++)
    {

        // SKip duplicates for the anchor i
        if (i > 0 && arr[i] == arr[i - 1])
        {
            continue;
        }

        // STEP 3: PINCH Step
        int left = i + 1;
        int right = N - 1;
        int target = -arr[i]; // We want left + right = -A

        while (left < right)
        {
            int curr_sum = arr[left] + arr[right];

            if (curr_sum == target)
            {
                // We found the triplet
                printf("%d %d %d\n", arr[i], arr[left], arr[right]);
                found = 1;

                // Move both pointers inward and skip duplicates
                left++;
                right--;

                // Skip left duplicates
                while (left < right && arr[left] == arr[left - 1])
                {
                    left++;
                }

                // Skip right duplicates
                while (left < right && arr[right] == arr[right + 1])
                {
                    right--;
                }
            }

            else if (curr_sum < target)
            {
                // Need more sum, move left pointer right
                left++;
            }
            else
            {
                // Need less sum, move right pointer left
                right--;
            }
        }
    }

    if (!found)
    {
        printf("NO triplets found\n");
    }

    free(arr);
    return 0;
}