#include <stdio.h>

#define MAXN 10005

typedef long long ll;

// Helper functions to replace messy macros
ll max(ll a, ll b)
{
    return (a > b) ? a : b;
}

ll max3(ll a, ll b, ll c)
{
    return max(max(a, b), c);
}

int A[MAXN];

/* The trick to remembering this struct is grouping it logically:
   4 variables for a normal segment, 4 variables for a mutated (squared) segment.
*/
typedef struct
{
    // NORMAL STATES (No squaring allowed)
    ll total; // Sum of the entire segment
    ll pre;   // Best prefix sum (must start at the left edge)
    ll suf;   // Best suffix sum (must end at the right edge)
    ll ans;   // Best subarray sum overall (anywhere in segment)

    // MUTATED STATES (Exactly ONE element is squared)
    ll total_sq; // Sum of entire segment (with one squared)
    ll pre_sq;   // Best prefix sum (with one squared)
    ll suf_sq;   // Best suffix sum (with one squared)
    ll ans_sq;   // Best subarray sum overall (with one squared)
} Seg;

// The heart of the logic: Gluing the Left and Right halves together
Seg combine(Seg L, Seg R)
{
    Seg S;

    // 1. TOTAL SUMS (Easy: just add them)
    S.total = L.total + R.total;
    S.total_sq = max(L.total_sq + R.total, L.total + R.total_sq);

    // 2. PREFIX SUMS (Must start from the left edge)
    S.pre = max(L.pre, L.total + R.pre);
    S.pre_sq = max3(L.pre_sq, L.total_sq + R.pre, L.total + R.pre_sq);

    // 3. SUFFIX SUMS (Must end at the right edge)
    S.suf = max(R.suf, R.total + L.suf);
    S.suf_sq = max3(R.suf_sq, R.total_sq + L.suf, R.total + L.suf_sq);

    // 4. BEST OVERALL SUBARRAY
    // It is either entirely in the Left, entirely in the Right, or crosses the middle
    S.ans = max3(L.ans, R.ans, L.suf + R.pre);

    // For the squared crossing, the squared element is either on the left OR the right
    ll cross_sq_left = L.suf_sq + R.pre;
    ll cross_sq_right = L.suf + R.pre_sq;

    S.ans_sq = max(max3(L.ans_sq, R.ans_sq, cross_sq_left), cross_sq_right);

    return S;
}

// The recursive divide step
Seg solve(int lo, int hi)
{
    // Base Case: We are down to a single element
    if (lo == hi)
    {
        Seg s;
        ll val = A[lo];
        ll val_sq = val * val;

        s.total = s.pre = s.suf = s.ans = val;
        s.total_sq = s.pre_sq = s.suf_sq = s.ans_sq = val_sq;

        return s;
    }

    // Divide and Conquer
    int mid = (lo + hi) / 2;
    return combine(solve(lo, mid), solve(mid + 1, hi));
}

int main()
{
    int N;
    scanf("%d", &N);
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &A[i]);
    }

    Seg res = solve(0, N - 1);

    // The final answer is the best overall subarray with a single mutation
    printf("%lld\n", res.ans_sq);

    return 0;
}