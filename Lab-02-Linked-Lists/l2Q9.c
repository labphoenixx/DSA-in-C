#include <stdio.h>

int main()
{
    int n;
    // 1. Read the size
    if (scanf("%d", &n) != 1)
        return 0;
    int *arr = (int *)malloc(n * sizeof(int));
    // int arr[n];
    //  2. Read the elements
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    // 3. STEP 1: SORT (Using Simple Bubble Sort)
    // We swap adjacent elements if they are in the wrong order
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                // Swap
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // 4. STEP 2: COUNT Parity Matches
    int evenMatch = 0;
    int oddMatch = 0;

    for (int i = 0; i < n; i++)
    {
        // Case A: Even Index AND Even Value
        if (i % 2 == 0 && arr[i] % 2 == 0)
        {
            evenMatch++;
        }
        // Case B: Odd Index AND Odd Value
        else if (i % 2 != 0 && arr[i] % 2 != 0)
        {
            oddMatch++;
        }
    }

    // 5. Print Output
    printf("%d, %d\n", evenMatch, oddMatch);

    return 0;
}