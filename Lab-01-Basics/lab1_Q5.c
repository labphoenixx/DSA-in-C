#include <stdio.h>
#include <stdlib.h>
void mergeArrays(int *A, int n1, int *B, int n2)
{
    int *C = (int *)malloc((n1 + n2) * sizeof(int));
    int i = 0, j = 0, k = 0;

    // 1. Compare elements and pick the smaller one
    while (i < n1 && j < n2)
    {
        if (A[i] < B[j])
        {
            C[k++] = A[i++]; // Take from A
        }
        else
        {
            C[k++] = B[j++]; // Take from B
        }
    }

    // 2. If Array A has leftovers, copy them
    while (i < n1)
    {
        C[k++] = A[i++];
    }

    // 3. If Array B has leftovers, copy them
    while (j < n2)
    {
        C[k++] = B[j++];
    }

    // Print the Merged Array
    for (int x = 0; x < n1 + n2; x++)
    {
        printf("%d ", C[x]);
    }
    printf("\n");
}

int main()
{
    int n1, n2;

    // Input Array 1
    scanf("%d", &n1);
    int *A = (int *)malloc(n1 * sizeof(int));
    for (int i = 0; i < n1; i++)
        scanf("%d", &A[i]);

    // Input Array 2
    scanf("%d", &n2);
    int *B = (int *)malloc(n1 * sizeof(int));
    for (int i = 0; i < n2; i++)
        scanf("%d", &B[i]);

    mergeArrays(A, n1, B, n2);

    return 0;
}