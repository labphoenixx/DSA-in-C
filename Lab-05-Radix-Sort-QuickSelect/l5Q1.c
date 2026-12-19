// Rectangle Sum

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int M, N;
    scanf("%d %d", &M, &N);

    int **mat = (int **)malloc((M + 1) * sizeof(int *));
    long long **prefix = (long long **)malloc((M + 1) * sizeof(long long *));

    // Build and read matrix simultaneously
    // While building prefix sum matrix
    for (int i = 0; i <= M; i++)
    {
        mat[i] = (int *)malloc((N + 1) * sizeof(int));
        prefix[i] = (long long *)malloc((N + 1) * sizeof(long long));

        for (int j = 0; j < N + 1; j++)
        {
            // Handle boundary cases
            if (i == 0)
            {
                prefix[0][j] = 0;
            }
            else if (j == 0)
            {
                prefix[i][0] = 0;
            }

            // Read matrix values and build prefix sum
            else
            {
                scanf("%d", &mat[i][j]);

                // prefix sum = Current + Top + Left - Diagonal
                prefix[i][j] = mat[i][j] + prefix[i - 1][j] + prefix[i][j - 1] - prefix[i - 1][j - 1];
            }
        }
    }

    // read coordinates of rectangle
    int a1, a2, b1, b2;
    scanf("%d %d %d %d", &a1, &b1, &a2, &b2);
    printf("\n");
    for (int i = 1; i <= M; i++)
    {
        for (int j = 1; j <= N; j++)
        {
            printf("%lld ", prefix[i][j]);
        }
        printf("\n");
    }

    // Sum of sub rectnagle
    // BottomRight - TopSide - LeftSide + TopLeftCorner
    long long sum = prefix[a2][b2]            // The whole area up to bottom-right
                    - prefix[a1 - 1][b2]      // Subtract area ABOVE the box
                    - prefix[a2][b1 - 1]      // Subtract area LEFT of the box
                    + prefix[a1 - 1][b1 - 1]; // Add back the corner subtracted twice
    printf("Sum = %lld\n", sum);

    return 0;
}