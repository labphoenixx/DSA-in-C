// Find first and last occurence of an element only using binary search

/* Yap:
    but, like the good thing is the input array is already sorted.
    So I thought using 2 binary search loops would be better :) . I tried one and it didn't work. :(
*/

#include <stdio.h>
#include <stdlib.h>

int find_first(int *arr, int n, int target)
{
    int first = -1;
    // int last =-1;

    int low = 0;
    int high = n - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target)
        {
            first = mid;
            high = mid - 1; // keep searching left side
        }
        else if (arr[mid] < target)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return first;
}

int find_last(int *arr, int n, int target)
{
    int last = -1;

    int low = 0;
    int high = n - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target)
        {
            last = mid;
            low = mid + 1; // Keep searching the right side to check if there's any other occurence of target
            // update last in that case
        }
        else if (arr[mid] < target)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return last;
}

int main()
{
    int n;
    scanf("%d", &n);

    int *arr = (int *)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    int T;
    scanf("%d", &T);

    int first = find_first(arr, n, T);
    int last = find_last(arr, n, T);

    printf("\n%d %d\n", first, last);

    return 0;
}