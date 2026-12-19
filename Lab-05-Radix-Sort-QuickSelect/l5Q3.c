// Equal XOR on sides
/* Yap: So the best alg I found was this:
    The Algorithm:(XOR = \oplus)

    Step 1: Calculate the total XOR of all elements in the array (excluding the first and last,
    as they can't be balanced based on the $2 \le i \le N-1$ constraint).

    Step 2: Maintain a prefix_xor variable. As you move from left to right, prefix_xor will represent
     $arr[1] \oplus .. \oplus arr[i-1]$.

    Step 3: The XOR of the right side can be found by:
    (Total_XOR) \oplus (left_xor) \oplus (arr[i]).
    If the result equals prefix_xor(I take it as left_xor), the index i is XOR-Balanced.
*/

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int N;
    scanf("%d", &N);

    // create array
    int *arr = (int *)malloc(N * sizeof(int));
    int total_xor = 0;

    // Step 1: Calculate total XOR
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &arr[i]);
        total_xor ^= arr[i];
    }

    // Step 2: Maintain left_xor and check for XOR-Balanced indices
    int left_xor = arr[0]; // Start with the first element as left_xor
    int found = 0;         // Flag for checking if there's at least one element being printed

    // Step 3: Right_xor = (Total_XOR) ^ (left_xor) ^ (arr[i]).
    printf("\n");
    for (int i = 1; i < N - 1; i++)
    // The index starts from 1 till N-2 in 0 based indexing
    // check problem statement (2 ≤ i ≤ N-1) for 1 based indexing
    {
        int right_xor = total_xor ^ (left_xor) ^ (arr[i]);
        if (right_xor == left_xor)
        {
            printf("%d ", i + 1);
            found = 1;
        }

        // Update left_xor for next itr
        left_xor ^= arr[i];
    }

    if (!found)
    {
        printf("-1");
    }

    printf("\n");

    free(arr);
    return 0;
}