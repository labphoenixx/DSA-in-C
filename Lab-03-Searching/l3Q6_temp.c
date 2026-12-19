//forgot to push my version of the file so this is temporary too


#include <stdio.h>

// Helper function to calculate f(x)
// Equation: 2*(x^3) - (x^2) + 5*x
long long calculate(long long x) {
    return (2 * x * x * x) - (x * x) + (5 * x);
}

int main() {
    long long Y;
    // 1. Read Y
    if (scanf("%lld", &Y) != 1) return 0;

    // 2. Binary Search Setup
    // The problem says x is between 0 and 80.
    // So we don't need huge numbers for low/high.
    int low = 0;
    int high = 80; 
    int ans = 0;

    // 3. Binary Search Loop
    while (low <= high) {
        int mid = low + (high - low) / 2;
        
        // Calculate the value for current guess 'mid'
        long long val = calculate(mid);

        // Check condition
        if (val <= Y) {
            // It fits! This might be the answer.
            ans = mid;
            
            // Can we find a BIGGER x that still fits?
            // Move Right
            low = mid + 1;
        } else {
            // Too big! We need a smaller x.
            // Move Left
            high = mid - 1;
        }
    }

    // 4. Print the best answer found
    printf("%d\n", ans);

    return 0;
}

