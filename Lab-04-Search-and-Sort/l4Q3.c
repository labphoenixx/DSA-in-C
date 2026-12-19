#include <stdio.h>
#include <stdlib.h>

// 1. Structure to hold the value and its original index
typedef struct
{
    int value;
    int index;
} Element;

// custom merge sort:
void merge(Element arr[], int l, int m, int r)
{
    int n1 = m - l + 1;
    int n2 = r - m;

    // Create temp arrays
    // left, right
    Element *L = (Element *)malloc(n1 * sizeof(Element));
    Element *R = (Element *)malloc(n2 * sizeof(Element));

    int i = 0, j = 0, k = l;

    // merge the temp arrays back into arr[l..r]
    while (i < n1 && j < n2)
    {
        if (L[i].value <= R[j].value)
        {
            arr[k++] = L[i++];
        }
        else
        {
            arr[k++] = R[j++];
        }
    }

    // copy remaining elements of L or R if any
    while (i < n1)
    {
        arr[k++] = L[i++];
    }
    while (j < n2)
    {
        arr[k++] = R[i++];
    }
}

// Merge sort
// Follow same algo taught in class
void merge_sort(Element arr[], int l, int r)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;   // mid element
        merge_sort(arr, l, m);     // merge sort left half
        merge_sort(arr, m + 1, r); // merge sort right half
        merge(arr, l, m, r);       // merge the sorted halves
    }
}

int main()
{
    int N, K;
    scanf("%d %d", &N, &K);

    Element *arr = (Element *)malloc(N * sizeof(Element));

    for (int i = 0; i < N; i++)
    {
        scanf("%d", &arr[i].value);
        arr[i].index = i; // store original index
        // V.V important
    }

    // Sort it using merge sort
    merge_sort(arr, 0, N - 1);

    // Move groupwise and find absolute difference (s.t it's >K):
    // Scan valid pairs
    int found = 0;
    int i = 0;

    while (i < N)
    {
        int j = i;
        int min_idx = arr[i].value;
        int max_idx = arr[i].value;

        // Find the group with same value
        // go till the end of the group
        // cuz we need only one pair
        while (j < N && arr[j].value == arr[i].value)
        {
            if (arr[j].index < min_idx)
                min_idx = arr[j].index;
            if (arr[j].index > max_idx)
                max_idx = arr[j].index;
            j++;
        }

        // Check if it's >K
        if ((max_idx - min_idx) > K)
        {
            printf("%d %d\n", min_idx, max_idx);
            found = 1;
            break;
        }

        // If not:
        // Move to next group
        i = j; // Starting idx is now the end of the current group
    }

    // Despite that it's not found, then:
    if (!found)
        printf("-1\n");

    return 0;
}