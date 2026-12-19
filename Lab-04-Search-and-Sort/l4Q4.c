// I wanted to try this on my own before looking at the right answer
//  Lite only if there are errors
// Ima comment it anyways
// Nah, it turned out good.

#include <stdio.h>
#include <stdlib.h>

int main()
{
    long long K;
    scanf("%lld", &K);

    // Binary search for largest X s.t X^2<=K
    long long left = 0;
    long long right = K; // Max possible value for X is K (when K=1, X=1)
    long long ans = 0;   // To store the largest X found

    while (left <= right)
    {
        long long mid = left + (right - left) / 2;

        // We deal with overflow by comparing X_current with K/X_current (X_current is mid lol)
        if (mid <= K / mid)
        {
            ans = mid;
            // We have an answer but I'm greedy
            // So I look for my next best option till I exhaust all my options
            left = mid + 1;
        }
        else
        {
            // My mid element is toooo big, gotta reduce the size of my search
            right = mid - 1;
        }
    }

    printf("\n%lld\n", ans);

    return 0;
}

// It worked!!!!!!!!!!!! Omg!!! I love it!
// I am Groot! :)