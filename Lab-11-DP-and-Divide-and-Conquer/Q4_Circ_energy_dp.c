// Circular Energy

/* Key Concepts
The problem can be likened to the "House Robber" problem, where the goal is to maximize the sum of non-adjacent elements in an array. The twist here is that the first and last elements of the array are also considered adjacent due to the circular arrangement. To tackle this, we can break the problem into two scenarios:

1) Exclude the last module and calculate the maximum energy from the first to the second-to-last module.
2) Exclude the first module and calculate the maximum energy from the second to the last module.
The final solution will be the maximum of the two scenarios. */

/* The code is structured into two main parts:

A function rob that calculates the maximum energy for a linear segment of the array.
The main function that handles input and orchestrates the calls to the rob function for both scenarios.
Key Functions:
rob(int *a, int lo, int hi): This function computes the maximum energy that can be generated from the subarray
 a[lo..hi] using dynamic programming. */

// Code explained
/*
1) Input Handling: The program starts by reading the number of modules N and their respective energy outputs into an array a.
2) Edge Case: If there is only one module, it directly prints its energy output since there are no adjacent modules to consider.
3) Dynamic Programming Logic:
->The rob function iterates through the specified range of the array, maintaining two variables prev1 and prev2 to store the maximum energy sums up to the previous two modules.
-> For each module, it decides whether to include the current module's energy output or not, based on the maximum energy calculated so far.
4) Final Calculation: The program computes the maximum energy for both scenarios (excluding the last and the first module) and prints the greater of the two. */

#include <stdio.h>

#define MAXN 1005

int a[MAXN];

long long rob(int a[], int low, int high)
{
    long long prev1 = 0, prev2 = 0, curr;
    for (int i = low; i <= high; i++)
    {
        curr = (prev1 > prev2 + a[i]) ? prev1 : prev2 + a[i];
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

int main()
{
    int N;
    scanf("%d", &N);

    for (int i = 0; i < N; i++)
        scanf("%d", &a[i]);

    if (N == 1)
    {
        printf("%d", a[0]);
        return 0;
    }

    long long option1 = rob(a, 0, N - 2); // take last 2 away
    long long option2 = rob(a, 1, N - 1); // take 1st away

    printf("%d", (option1 > option2) ? option1 : option2);

    return 0;
}