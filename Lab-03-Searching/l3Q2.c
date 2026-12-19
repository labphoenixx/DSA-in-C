// They already told the search alg to be used is Binary search, so lite

#include <stdio.h>
#include <stdlib.h>

// Binary search
int findPeakEle(int *arr, int n)
{
    int low = 0;
    int high = n - 1;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] < arr[mid + 1])
        {
            low = mid + 1;
            // The neighbour is higher so we're in upward slope. Thus peak is towards the right.
        }
        else
        {
            high = mid;
            // We're in downward slope. Thus peak is towards the left. mid can be the peak as well,
            //  so we don't do mid-1.
            // So we just update the search range
        }
    }
    // low==high is the peak index
    return low;
}

int main()
{
    int n;
    scanf("%d", &n);

    int *arr = (int *)malloc(n * sizeof(int));

    // insert ele to arr
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    int pidx = findPeakEle(arr, n);
    printf("\n%d\n", pidx);

    free(arr);
    return 0;
}
