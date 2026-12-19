// I like it cuz it's like MPI
#include <stdio.h>
#include <stdlib.h>

// define structure
typedef struct
{
    int start;
    int end;
} Interval;

int main()
{
    int N;
    scanf("%d", &N);

    Interval *arr = (Interval *)malloc(N * sizeof(Interval));

    for (int i = 0; i < N; i++)
        scanf("%d %d", &arr[i].start, &arr[i].end);

    // Bubble sort: cuz I love it
    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - i - 1; j++)
        {
            // Swap if current start > next start
            // OR if starts are equal, but current end > next end
            if (arr[j].start > arr[j + 1].start || (arr[j].start == arr[j + 1].start && arr[j].end > arr[j + 1].end))
            {
                // Swap!
                Interval temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Check connectivity and print sorted list as we go
    // print the first interval
    printf("%d %d\n", arr[0].start, arr[0].end);
    int max_reach = arr[0].end; // Max reach of the current connected component
    int contiguous = 1;         // to check if it's contiguous or not

    for (int i = 0; i < N; i++)
    {
        // print as we go
        printf("%d %d\n", arr[i].start, arr[i].end);

        // check if current block starts STRICTLY AFTER max_reach  of prev block
        // then gap's there and flag=0
        if (arr[i].start > max_reach)
        {
            contiguous = 0;
        }

        // Update the furthest point we can reach
        // We only extend max_reach if this block actually goes further
        if (arr[i].end > max_reach)
        {
            max_reach = arr[i].end;
        }
    }

    (contiguous) ? printf("Contiguous\n") : printf("Fragmented\n");

    return 0;
}