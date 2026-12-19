#include <stdio.h>

int main()
{
    int n;
    // 1. Read size
    if (scanf("%d", &n) != 1)
        return 0;

    int k;
    // 2. Read the limit K
    scanf("%d", &k);

    int *arr = (int *)malloc(n * sizeof(int));
    // int arr[n];
    //  3. Read array elements
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    // 4. STEP 1: SORT (Bubble Sort)
    // We sort so that the difference between any 'range' of elements
    // is just (last - first).
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // 5. STEP 2: SLIDING WINDOW
    int maxCount = 0;
    int left = 0;

    // 'right' expands the window forward
    for (int right = 0; right < n; right++)
    {

        // While the gap is too big (> K), shrink from the left
        while ((arr[right] - arr[left]) > k)
        {
            left++;
        }

        // Calculate current window size
        int currentSize = right - left + 1;

        // Keep the biggest size found so far
        if (currentSize > maxCount)
        {
            maxCount = currentSize;
        }
    }

    printf("%d\n", maxCount);

    return 0;
}