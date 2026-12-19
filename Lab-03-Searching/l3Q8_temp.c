//temporary cuz I forgot to push my code from laptop

#include <stdio.h>

// Helper Function: Check if a specific capacity works
// "Can we ship these N packages within D days using a ship of size 'capacity'?"
int canShip(int weights[], int n, int D, int capacity) {
    int daysNeeded = 1; // Start on Day 1
    int currentLoad = 0;

    for (int i = 0; i < n; i++) {
        // If adding this package exceeds capacity, we must ship today 
        // and start a new load tomorrow.
        if (currentLoad + weights[i] > capacity) {
            daysNeeded++;       // New day
            currentLoad = weights[i]; // Start new load with current item
        } else {
            currentLoad += weights[i]; // Add to current day's load
        }
    }
    
    // Return true (1) if we finished within the limit D
    return (daysNeeded <= D); 
}

int main() {
    int n, D;
    // 1. Read Inputs
    if (scanf("%d %d", &n, &D) != 2) return 0;

    int weights[n];
    int maxVal = 0;
    int sumVal = 0;

    // 2. Read Weights and calculate Search Range
    for (int i = 0; i < n; i++) {
        scanf("%d", &weights[i]);
        if (weights[i] > maxVal) maxVal = weights[i]; // Low bound
        sumVal += weights[i];                         // High bound
    }

    // 3. Binary Search on Answer
    int low = maxVal;    // Minimum capacity must handle the heaviest item
    int high = sumVal;   // Maximum capacity handles everything at once
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (canShip(weights, n, D, mid)) {
            // It works! Can we find a smaller (cheaper) capacity?
            ans = mid;
            high = mid - 1; // Try Left
        } else {
            // Too small! We need more capacity.
            low = mid + 1;  // Try Right
        }
    }

    // 4. Print Result
    printf("%d\n", ans);

    return 0;
}

