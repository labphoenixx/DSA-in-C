// The Matrix Perimeter Erosion

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int N, M;
    scanf("%d %d", &N, &M);

    int arr[100][100];

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }

    int top = 0, bottom = N - 1, left = 0, right = M - 1;

    int layer = 1;

    while ((top < bottom) && (left < right))
    {

        int temp[400]; // To store the perimeter elements
        int k = 0;     // Count of elements in the perimeter

        // TOP row  (left->right):
        for (int j = left; j <= right; j++)
        {
            temp[k++] = arr[top][j];
        }

        // RIGHT column (top->bottom):
        for (int i = top + 1; i <= bottom; i++)
        {
            temp[k++] = arr[i][right];
        }

        // BOTTOM row (right->left)
        for (int j = right - 1; j >= left; j--)
        {
            temp[k++] = arr[bottom][j];
        }

        // LEFT column (bottom->top)
        for (int i = bottom - 1; i > top; i--)
        {
            temp[k++] = arr[i][left];
        }

        // ROTATE:
        if (layer % 2 == 1)
        {
            // clockwise ->right rotate
            int last = temp[k - 1];
            for (int i = k - 1; i > 0; i--)
            {
                temp[i] = temp[i - 1];
            }
            temp[0] = last;
        }

        else
        {
            // counterclockwise -> left rotate
            int first = temp[0];
            for (int i = 0; i < k - 1; i++)
            {
                temp[i] = temp[i + 1];
            }

            temp[k - 1] = first;
        }

        // PUT IT BACK:
        int t = 0;
        for (int j = left; j <= right; j++)
        {
            arr[top][j] = temp[t++];
        }

        // RIGHT column (top->bottom):
        for (int i = top + 1; i <= bottom; i++)
        {
            arr[i][right] = temp[t++];
        }

        // BOTTOM row (right->left)
        for (int j = right - 1; j >= left; j--)
        {
            arr[bottom][j] = temp[t++];
        }

        // LEFT column (bottom->top)
        for (int i = bottom - 1; i > top; i--)
        {
            arr[i][left] = temp[t++];
        }
        // Move to next layer
        top++;
        bottom--;
        left++;
        right--;
        layer++;
    }

    // Print matrix

    for (int i = 0; i < N; i++)
    {

        for (int j = 0; j < M; j++)
        {

            printf("%d ", arr[i][j]);
        }

        printf("\n");
    }
    return 0;
}