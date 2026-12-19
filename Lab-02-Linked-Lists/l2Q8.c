#include <stdio.h>

// Helper function to Sort an array (Bubble Sort)
// Easy to remember: "Nested loops, swap if wrong order"
void sortArray(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main()
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    // Allocate memory
    int *arrA = (int *)malloc(n * sizeof(int));
    // int arrA[n];
    int *arrB = (int *)malloc((n + 2) * sizeof(int));
    // int arrB[n + 2]; // B has 2 extra elements

    // 1. Read Input
    for (int i = 0; i < n; i++)
        scanf("%d", &arrA[i]);
    for (int i = 0; i < n + 2; i++)
        scanf("%d", &arrB[i]);

    // 2. Sort both arrays
    sortArray(arrA, n);
    sortArray(arrB, n + 2);

    // 3. Compare with Two Pointers
    int ptrA = 0;
    int ptrB = 0;

    // Loop through the larger array (B)
    while (ptrB < n + 2)
    {

        // CHECK: If ptrA is still valid AND values match
        if (ptrA < n && arrA[ptrA] == arrB[ptrB])
        {
            // It's a match! Move both pointers forward.
            ptrA++;
            ptrB++;
        }
        else
        {
            // MISMATCH!
            // This means arrB[ptrB] is one of the new elements.
            printf("%d ", arrB[ptrB]);

            // Move ONLY the B pointer to skip the extra element.
            // We keep ptrA where it is to compare with the next B element.
            ptrB++;
        }
    }

    printf("\n");
    return 0;
}