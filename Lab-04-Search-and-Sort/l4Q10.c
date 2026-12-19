#include <stdio.h>
#include <stdlib.h>

// Helper: Calculate total tax collected if the Cap is 'C'
long long calculateTotalTax(int incomes[], int N, int C)
{
    long long total = 0;
    for (int i = 0; i < N; i++)
    {
        if (incomes[i] <= C)
        {
            total += incomes[i]; // Citizen pays full income
        }
        else
        {
            total += C; // Citizen pays the Cap amount
        }
    }
    return total;
}

int main()
{
    int N;
    long long G; // Target revenue (use long long to be safe)

    // 1. Read Inputs
    if (scanf("%d %lld", &N, &G) != 2)
        return 0;

    int *incomes = (int *)malloc(N * sizeof(int));
    int max_val = 0;
    long long total_possible_income = 0;

    for (int i = 0; i < N; i++)
    {
        scanf("%d", &incomes[i]);
        if (incomes[i] > max_val)
            max_val = incomes[i];
        total_possible_income += incomes[i];
    }

    // 2. Edge Case: Impossible
    // Even if we tax everyone 100%, can we reach G?
    if (total_possible_income < G)
    {
        printf("-1\n");
        return 0;
    }

    // 3. Binary Search on the "Cap" (Answer)
    int low = 0;
    int high = max_val;
    int ans = -1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        // Check if this Cap gives us enough money
        if (calculateTotalTax(incomes, N, mid) >= G)
        {
            ans = mid;      // Possible answer!
            high = mid - 1; // Try to find a smaller (fairer) Cap
        }
        else
        {
            low = mid + 1; // Not enough money, raise the Cap
        }
    }

    printf("%d\n", ans);
    return 0;
}