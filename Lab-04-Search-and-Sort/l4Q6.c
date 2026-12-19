// Finding the Middle Score

//<yap incoming>
/* I didn't know why they made the fuss abt using only binary search but I thought a simpler approach might
    be to directly print arr[(R-1)/2][(C-1)/2]

    Since the matrix is sorted from lowest to highest in each row so it should be in the middle of the matrix
    right?

    BUT NO! I didn't realise till I looked at the 2nd test case that there's no rule that says the
    columns are from lowest to highest too! Which means I either make a new list to find my median or I
    use the binary search method as recommended.
*/

/* Suggested approach:
    Outer Loop (Guess the Number):Imagine a range from the smallest number in the matrix to the largest.
     We pick the middle number (mid) and ask:
     "If I sorted the matrix, would this number land in the middle or after?"

     Inner Loop (The Verification):To answer the question above, we need to count how many numbers are
     smaller than mid.Since we cannot use linear search, we iterate through every row and run a Binary
     Search inside that row to count the elements quickly.

     The Logic:If count < desired: Our guess is too small. Go Higher ($\uparrow$).
     If count >= desired: Our guess might be the median (or too big).
     Save it, but try to go Lower ($\downarrow$) to be precise.
*/

#include <stdio.h>
#include <stdlib.h>

// helper function for ninary search on each row
int count_in_row(int *row, int C, int target)
{
    int low = 0;
    int high = C - 1;
    int count = 0;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (row[mid] <= target)
        {
            count = mid + 1; // All elements from 0 to mid are <= target
            low = mid + 1;   // I'm moving right to check if there's any more ele that's <= target
        }
        else
        {
            high = mid - 1; // Move left to find smaller elements
            // cuz rn it's not <= target
        }
    }

    return count;
}

int main()
{
    int R, C;
    scanf("%d %d", &R, &C);

    int **mat = (int **)malloc(R * sizeof(int *));
    for (int i = 0; i < R; i++)
    {
        mat[i] = (int *)malloc(C * sizeof(int));
    }

    int minVal = 1000000000; // Like I hope there's no way minimum value of the matrix is greater than this in the matrix
    // I just wanna compare and find min ele of the matrix mat!
    int maxVal = -1; // Cuz Q said it'll have only +ve ints ;)

    // Read input
    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            scanf("%d", &mat[i][j]);
        }

        // Min ele is somewhere in first column
        // Max ele is somewhere in last column
        if (mat[i][0] < minVal)
        {
            minVal = mat[i][0];
        }
        if (mat[i][C - 1] > maxVal)
        {
            maxVal = mat[i][C - 1];
        }
    }

    // DOuble binary loop starts here:
    int desired = (R * C) / 2 + 1; // The position of the median in the sorted order

    int low = minVal;
    int high = maxVal;
    int median = 0; // It's fine cuz 0 ain't +ve

    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        int count = 0;
        // count how many nums in the matrix are <=mid

        for (int i = 0; i < R; i++)
        {
            count += count_in_row(mat[i], C, mid);
        }

        if (count >= desired)
        {
            median = mid;   // mid is a potential median, but let's see if we can find a smaller one
            high = mid - 1; // Move left to find a smaller median
        }
        else
        {
            // not enough num, mid's too small
            low = mid + 1; // Move right to find a larger median
        }
    }

    printf("\n%d\n", median);

    return 0;
}

// It took me freaking 1hr to solve this!
// Please don't make typos :()
