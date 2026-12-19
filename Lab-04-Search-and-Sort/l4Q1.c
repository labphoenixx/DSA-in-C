// We were asked to find an element in a 2d matrix but luckily, it's gonna be sorted
// This approach is better than the binary search method at least

/* Idea:
The staircase method:
1) (hint used) Start from top right vorner
2) Move:
    Is the number too big? Go Left (<-).
    Is the number too small? Go Down (|).
                                      V
*/

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int M, N;
    scanf("%d %d", &M, &N);

    int **mat = (int **)malloc(M * sizeof(int *));
    for (int i = 0; i < M; i++)
    {
        mat[i] = (int *)malloc(N * sizeof(int));
    }

    // Read:
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < N; j++)
        {
            scanf("%d", &mat[i][j]);
        }
    }

    // Get K:
    int K;
    scanf("%d", &K);

    // Staircase method:
    int i = 0;
    int j = N - 1;
    // top-right corner

    while (i < M && j >= 0)
    {
        if (mat[i][j] > K)
        {
            // Our key is smaller so:
            //  Go left (since it's sorted, left is smaller)
            j--;
        }
        else if (mat[i][j] < K)
        {
            // Our key's larger than the top right ele (last ele in 1st row)
            // So, go down!!!!!!!
            i++;
        }
        else
        {
            // We found it!!!!!!
            printf("Found at: %d %d", i, j);

            // Free memory at the end:
            for (int i = 0; i < M; i++)
            {
                free(mat[i]);
            }
            free(mat);

            return 0;
        }
    }

    // Despite all that, if we didn't find it and exit the loop then, print -1:
    printf("-1");

    // Free memory at the end:
    for (int i = 0; i < M; i++)
    {
        free(mat[i]);
    }
    free(mat);

    return 0;
}