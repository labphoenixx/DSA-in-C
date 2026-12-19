#include <stdio.h>
#include <stdlib.h>

// Helper Function: Merge two sorted halves and count inversions
long long merge(int arr[], int temp[], int left, int mid, int right) {
    int i = left;       // Index for Left subarray
    int j = mid + 1;    // Index for Right subarray
    int k = left;       // Index for Temp array
    long long inv_count = 0;

    // Compare and Merge
    while ((i <= mid) && (j <= right)) {
        if (arr[i] <= arr[j]) {
            // No inversion, just copy from Left
            temp[k++] = arr[i++];
        } else {
            // INVERSION FOUND!
            // arr[i] > arr[j], so arr[i] AND everything after it in Left
            // are greater than arr[j].
            temp[k++] = arr[j++];
            
            // The Magic Formula: Add all remaining elements in Left
            inv_count += (mid - i + 1); 
        }
    }

    // Copy remaining elements from Left (if any)
    while (i <= mid)
        temp[k++] = arr[i++];

    // Copy remaining elements from Right (if any)
    while (j <= right)
        temp[k++] = arr[j++];

    // Copy back from temp to original array
    for (i = left; i <= right; i++)
        arr[i] = temp[i];

    return inv_count;
}

// Recursive Merge Sort Function
long long mergeSort(int arr[], int temp[], int left, int right) {
    long long mid, inv_count = 0;
    
    if (right > left) {
        mid = (right + left) / 2;

        // 1. Count inversions in Left half
        inv_count += mergeSort(arr, temp, left, mid);
        
        // 2. Count inversions in Right half
        inv_count += mergeSort(arr, temp, mid + 1, right);

        // 3. Count split inversions during Merge
        inv_count += merge(arr, temp, left, mid, right);
    }
    
    return inv_count;
}

int main() {
    int n;
    // 1. Read Size
    if (scanf("%d", &n) != 1) return 0;

    int * arr = (int*)malloc(n*sizeof(int));
    int temp[n]; // Temporary array for merging

    // 2. Read Array
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // 3. Solve using Merge Sort
    long long result = mergeSort(arr, temp, 0, n - 1);

    // 4. Print Result
    printf("%lld\n", result);

    free(arr);
    return 0;
}
