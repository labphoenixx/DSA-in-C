#include <stdio.h>
#include <stdlib.h> // Required for qsort

#define Max 100
int A[Max], B[Max];

// 1. Comparator function for qsort
int compare(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

void findUnion(int A[], int n1, int B[], int n2)
{
    printf("Union: ");
    int i = 0, j = 0;

    // Traverse both arrays
    while (i < n1 && j < n2)
    {
        if (A[i] < B[j])
        {
            printf("%d ", A[i++]); // Print smaller, move A
        }
        else if (B[j] < A[i])
        {
            printf("%d ", B[j++]); // Print smaller, move B
        }
        else
        {                        // They are equal
            printf("%d ", A[i]); // Print once
            i++;
            j++; // Move BOTH
        }
    }

    // Print remaining elements (if any)
    while (i < n1)
        printf("%d ", A[i++]);
    while (j < n2)
        printf("%d ", B[j++]);

    printf("\n");
}

void findIntersection(int A[], int n1, int B[], int n2)
{
    printf("Intersection: ");
    int i = 0, j = 0, count = 0;

    while (i < n1 && j < n2)
    {
        if (A[i] < B[j])
        {
            i++; // Skip smaller in A
        }
        else if (B[j] < A[i])
        {
            j++; // Skip smaller in B
        }
        else
        { // Match found!
            printf("%d ", A[i]);
            i++;
            j++;
            count++;
        }
    }

    if (count == 0)
        printf("(None)");
    printf("\n");
}

int main()
{
    int n1, n2;

    // Input A
    scanf("%d", &n1);
    // int A[n1];
    for (int i = 0; i < n1; i++)
        scanf("%d", &A[i]);

    // Input B
    scanf("%d", &n2);
    // int B[n2];
    for (int i = 0; i < n2; i++)
        scanf("%d", &B[i]);

    // SORTING IS MANDATORY FOR THIS METHOD
    qsort(A, n1, sizeof(int), compare);
    qsort(B, n2, sizeof(int), compare);

    findUnion(A, n1, B, n2);
    findIntersection(A, n1, B, n2);

    return 0;
}