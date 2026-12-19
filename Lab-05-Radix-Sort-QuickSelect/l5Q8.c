// Conference Hall (Merge Intervals)

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int start;
    int end;
} Interval;

int main()
{
    int N;
    scanf("%d", &N);

    // Take input
    Interval *arr = (Interval *)malloc(N * sizeof(Interval));
    for (int i = 0; i < N; i++)
    {
        scanf("%d %d", &arr[i].start, &arr[i].end);
    }

    // Sort the start times
    // It's BUBBLE SORT TIME!!!!!!!
    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - i - 1; j++)
        {
            if (arr[j].start > arr[j + 1].start)
            {
                // Then swap:
                Interval temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    printf("\n");
    // Merge intervals:
    int curr_start = arr[0].start;
    int curr_end = arr[0].end;

    for (int i = 1; i < N; i++)
    {

        // Case A: There's overlap
        // So start is <= curr_end
        // It makes sense cuz meet is continuous if end is before or exactly at end

        if (arr[i].start <= curr_end)
        {
            // Merge them
            // new end is whiever ends later
            if (arr[i].end > curr_end)
            {
                curr_end = arr[i].end;
            }
        }

        else
        {
            // Case B: No overlap, print the previous interval and move on to next
            printf("%d %d\n", curr_start, curr_end);
            curr_start = arr[i].start;
            curr_end = arr[i].end;
        }
    }

    // Print last interval
    printf("%d %d\n", curr_start, curr_end);

    free(arr);
    return 0;
}