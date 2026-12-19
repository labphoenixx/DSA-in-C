// The Divisor-Based Ranker

/* Rules:
    1. Primary Rule: Sort in ascending order of the number of divisors (numbers with fewer
divisors must appear first).
    2. Tie-Breaking Rule: If two numbers have the same number of divisors, the larger
numerical value must appear first.
*/

#include <stdio.h>
#include <stdlib.h>

// I'm defining a struct to hold the number and the div count together for easier sorting
typedef struct
{
    int value;
    int div_count;
} NumData;

// Function to count the number of divisors of a number
int count_div(int N)
{
    int count = 0;
    for (int i = 1; i * i <= N; i++)
    {
        if (N % i == 0)
        {
            count++; // i is a divisor
            if (i != N / i)
            { // Count the complementary divisor if it's different
                count++;
            }
        }
    }

    return count;
}

int main()
{
    int N;
    scanf("%d", &N);

    NumData *arr = (NumData *)malloc(N * sizeof(NumData));

    // read input and find div_count simultaneaously
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &arr[i].value);
        arr[i].div_count = count_div(arr[i].value);
    }

    // Bubble sort!!!
    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - i - 1; j++)
        {
            int swap = 0; // Flag to check if we need to swap

            // Rule 1: Sort by div_count
            if (arr[j].div_count > arr[j + 1].div_count)
            {
                swap = 1;
            }

            // Rule 2: If div_count is the same, sort by value in descending order
            else if (arr[j].div_count == arr[j + 1].div_count && arr[j].value < arr[j + 1].value)
            {
                swap = 1;
            }

            if (swap)
            {
                NumData temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // print weirdly-sorted array
    printf("\n");
    for (int i = 0; i < N; i++)
    {
        printf("%d ", arr[i].value);
    }
    printf("\n");

    free(arr);
    return 0;
}