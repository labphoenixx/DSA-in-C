#include <stdio.h>
#include <stdlib.h> // Required for qsort

#define MAX 100
int arr[MAX];

// Standard comparator function for qsort
int compare(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

int main()
{
    int n;

    // 1. Input
    scanf("%d", &n);
    // int arr[n];
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    // 2. Sort the array (Crucial Step)
    // This groups duplicates: 10 20 20 10 -> 10 10 20 20
    qsort(arr, n, sizeof(int), compare);

    // 3. Count Frequencies
    for (int i = 0; i < n; i++)
    {
        int count = 1;

        // While the next element is the same as the current one...
        // Increment count and move 'i' forward effectively skipping the duplicate
        while (i < n - 1 && arr[i] == arr[i + 1])
        {
            count++;
            i++;
        }

        // Print result for this group
        printf("%d -> %d\n", arr[i], count);
    }

    return 0;
}