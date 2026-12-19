// Search in Rotated Sorted Array

/* Yap session:
My original idea was to find the pivot and then check which part to pick and do binary search.
But, there's an easier method. Just "pick up the sorted half and check if target is present". So I have to find
 which side is normal first.

Gemini's explanation of the idea:

1.Am I sorted on the left? (low <= mid)
If yes: Is my target in that range? -> Move there.
If no: Move to the other side.

2.Otherwise (I must be sorted on the right)
If yes: Is my target in that range? -> Move there.
If no: Move to the other side.
*/

#include <stdio.h>
#include <stdlib.h>

int search_rotated_array(int *arr, int n, int target)
{
    int low = 0;
    int high = n - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        // Case 1: Mid is the target I need
        if (arr[mid] == target)
        {
            return mid;
        }

        // Case 2: Left half is sorted
        if (arr[low] <= arr[mid])
        {
            // Is my target in the range?
            if (target >= arr[low] && target <= arr[mid])
            {
                high = mid - 1;
            }
            else
            {
                // it's in the right side
                low = mid + 1;
            }
        }

        // Case 3: Right half is sorted
        else
        {
            // Is my target in range?
            if (target >= arr[mid] && target <= arr[high])
            {
                low = mid + 1;
                // Shift right
            }
            else
            {
                // Shift left cuz it ain't here bro
                high = mid - 1;
            }
        }
    }

    return -1; // not found
}

int main()
{
    int n, target;
    scanf("%d", &n);

    int *arr = (int *)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    scanf("%d", &target);

    int res = search_rotated_array(arr, n, target);
    printf("\n%d\n", res);

    free(arr);

    return 0;
}