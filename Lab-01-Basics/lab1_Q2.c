// Q2 : Matrix Multiplication

/* Write a program to multiply two matrices.
1. Read two matrices A and B
2. Check if multiplication is possible (Condition: C1 == R2). If not, print "Not Possible".
3. Implement a function multiplyMatrices() that computes the product.
4. Print the resulting matrix.  */

#include <stdio.h>

#define MAX 10
int A[MAX][MAX];
int B[MAX][MAX];
int C[MAX][MAX];

int isPossible(int r1, int c1, int r2, int c2)
{
    return (c1 == r2);
}

void multiplyMatrices(int r1, int c1, int r2, int c2, int result[MAX][MAX])
{
    for (int i = 0; i < r1; i++)
    {
        for (int j = 0; j < c2; j++)
        {
            result[i][j] = 0; // Parallely filling the matrix
            for (int k = 0; k < c1; k++)
            {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

void printMatrix(int r1, int c2, int result[MAX][MAX])
{
    printf("C matrix:\n");
    for (int i = 0; i < r1; i++)
    {
        for (int j = 0; j < c2; j++)
        {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    int r1, c1;
    scanf("%d %d", &r1, &c1);

    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (i < r1 && j < c1)
                scanf("%d", &A[i][j]);

            else
                A[i][j] = 0;
        }
    }

    int r2, c2;
    scanf("%d %d", &r2, &c2);

    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            if (i < r2 && j < c2)
                scanf("%d", &B[i][j]);

            else
                B[i][j] = 0;
        }
    }

    if (!isPossible(r1, c1, r2, c2))
    {
        printf("Not Possible\n");
        return 0;
    }

    multiplyMatrices(r1, c1, r2, c2, C);
    printMatrix(r1, c2, C);

    return 0;
}