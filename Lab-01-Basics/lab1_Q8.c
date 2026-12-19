#include <stdio.h>
#include <stdlib.h>

// Helper function to reverse a part of the array
void reverse(int arr[], int start, int end)
{
    while (start < end)
    {
        int temp = arr[start];
        arr[start] = arr[end];
        arr[end] = temp;
        start++;
        end--;
    }
}

void rotateLeft(int arr[], int n, int k)
{
    k = k % n;              // Handle cases where k > n
    reverse(arr, 0, k - 1); // Reverse first k
    reverse(arr, k, n - 1); // Reverse remaining
    reverse(arr, 0, n - 1); // Reverse all
}

void rotateRight(int arr[], int n, int k)
{
    k = k % n;              // Handle cases where k > n
    reverse(arr, 0, n - 1); // Reverse all
    reverse(arr, 0, k - 1); // Reverse first k
    reverse(arr, k, n - 1); // Reverse remaining
}

int main()
{
    int n, d, k;

    // Input Size and Array
    scanf("%d", &n);
    int *arr = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    // Input Direction and K
    scanf("%d", &d);
    scanf("%d", &k);

    if (d == 0)
    {
        rotateLeft(arr, n, k);
    }
    else
    {
        rotateRight(arr, n, k);
    }

    // Print Result
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    free(arr);
    return 0;
}