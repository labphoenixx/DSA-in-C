#include <stdio.h>
#include <limits.h> // For INT_MIN and INT_MAX

// Helper function to find max of two numbers
int max(int a, int b) { return (a > b) ? a : b; }
// Helper function to find min of two numbers
int min(int a, int b) { return (a < b) ? a : b; }

double findMedian(int* arr1, int n, int* arr2, int m) {
    // Ensure arr1 is the smaller array to save time
    if (n > m) return findMedian(arr2, m, arr1, n);

    int low = 0, high = n;
    // We need (n + m + 1) / 2 elements on the left side
    int totalLeft = (n + m + 1) / 2;

    while (low <= high) {
        // Cut 1: Pick 'mid' elements from Array 1
        int cut1 = (low + high) / 2;
        // Cut 2: Pick the rest from Array 2
        int cut2 = totalLeft - cut1;

        // Get values around the cuts. Use INF if cut is at edges.
        // L1, R1 are elements around cut in Array 1
        int l1 = (cut1 == 0) ? INT_MIN : arr1[cut1 - 1];
        int r1 = (cut1 == n) ? INT_MAX : arr1[cut1];

        // L2, R2 are elements around cut in Array 2
        int l2 = (cut2 == 0) ? INT_MIN : arr2[cut2 - 1];
        int r2 = (cut2 == m) ? INT_MAX : arr2[cut2];

        // CHECK VALIDITY
        if (l1 <= r2 && l2 <= r1) {
            // Found the perfect cut!
            
            // If total number of elements is ODD
            if ((n + m) % 2 != 0) {
                return (double)max(l1, l2);
            } 
            // If total number of elements is EVEN
            else {
                return (max(l1, l2) + min(r1, r2)) / 2.0;
            }
        }
        else if (l1 > r2) {
            // We took too much from Array 1 (L1 is too big). Move Left.
            high = cut1 - 1;
        }
        else {
            // We took too little from Array 1 (L2 is too big). Move Right.
            low = cut1 + 1;
        }
    }
    return 0.0;
}

int main() {
    int n, m;

    // 1. Read Array 1
    if (scanf("%d", &n) != 1) return 0;
    int arr1[n];
    for (int i = 0; i < n; i++) scanf("%d", &arr1[i]);

    // 2. Read Array 2
    if (scanf("%d", &m) != 1) return 0;
    int arr2[m];
    for (int i = 0; i < m; i++) scanf("%d", &arr2[i]);

    // 3. Compute Median
    double result = findMedian(arr1, n, arr2, m);

    // 4. Print Result to 2 decimal places
    printf("%.2f\n", result);

    return 0;
}

