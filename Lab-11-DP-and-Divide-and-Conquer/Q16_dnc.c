#include <stdio.h>
#include <stdlib.h>

#define MAXN 100005

long long A[MAXN], tmp[MAXN];
long long K;
long long pairCount;

void mergeSort(int lo, int hi)
{
    if (lo >= hi)
        return;
    int mid = (lo + hi) / 2;
    mergeSort(lo, mid);
    mergeSort(mid + 1, hi);

    /* Count important pairs: A[i] > K*A[j], i in left, j in right.
       Both halves are sorted; use two-pointer sweep. */
    int ptr = lo;
    for (int j = mid + 1; j <= hi; j++)
    {
        while (ptr <= mid && A[ptr] <= K * A[j])
            ptr++;
        pairCount += (mid - ptr + 1);
    }

    /* Standard merge (sort in place) */
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi)
        tmp[k++] = (A[i] <= A[j]) ? A[i++] : A[j++];
    while (i <= mid)
        tmp[k++] = A[i++];
    while (j <= hi)
        tmp[k++] = A[j++];
    for (i = lo; i <= hi; i++)
        A[i] = tmp[i];
}

int main()
{
    int N;
    scanf("%d %lld", &N, &K);
    for (int i = 0; i < N; i++)
        scanf("%lld", &A[i]);
    pairCount = 0;
    mergeSort(0, N - 1);
    printf("%lld\n", pairCount);
    return 0;
}
