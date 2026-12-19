// eqn given:  f(x) = 2(x^3) − (x^2) + 5x.
//  for a given Y they asked to find largest x such that f(x)<=Y

// Yap: it's simple only, lite. Good thing: X is b/w 0 and 80.

#include <stdio.h>
#include <stdlib.h>

long long f(long long x)
{
    return 2 * (x * x * x) - (x * x) + 5 * x;
}

int findLargestX(long long Y)
{
    int low = 0;
    int high = 80;
    int ans = -1; // in case no valid x found

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (f(mid) <= Y)
        {
            ans = mid;
            low = mid + 1; // Greedy approach, we try to find the largest x. so we shift right
        }
        else
        {
            high = mid - 1;
        }
    }

    return ans;
}

int main()
{
    long long Y;
    scanf("%lld", &Y);

    int X_large = findLargestX(Y);
    printf("\n%d\n", X_large);

    return 0;
}
