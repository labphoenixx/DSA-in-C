// Best Time to Buy and Sell Stock IV

/* Key Concepts
The main idea behind this problem is to maximize profit from stock transactions given a limit on the number of transactions (K). Here are some key concepts to understand:

1) Transactions: A transaction consists of buying and then selling a stock. You cannot hold multiple stocks at once, meaning you must sell before you can buy again.
2) Dynamic Programming: We will use a dynamic programming approach to keep track of profits after each transaction.
3) State Tracking: We will maintain two arrays: buy[k] and sell[k], where:
    ->buy[k] represents the maximum profit after buying in transaction k.
    ->sell[k] represents the maximum profit after selling in transaction k.
4) Greedy Approach: If the number of transactions allowed (K) is greater than or equal to half the number of days (N), we can treat it as an unlimited transaction problem.
 */

// Code implementation
/*
1) Input Reading: The program starts by reading the number of days N and the maximum number of transactions K. It then reads the stock prices into an array.
2) Greedy Case: If K is greater than or equal to N/2, the program calculates the profit by summing up all the positive differences between consecutive days, which represents buying on one day and selling on the next.
3) Dynamic Programming Initialization: The buy array is initialized to a very low value (negative infinity) to represent that no stock has been bought yet, while the sell array is initialized to zero, indicating no profit has been made.
4) Main Logic: The nested loops iterate through each day and each transaction. For each day, it calculates the best possible profit for both buying and selling states, updating the buy and sell arrays accordingly.
5) Output: Finally, the maximum profit after K transactions is printed. */
#include <stdio.h>
#include <string.h>
#include <limits.h>

#define MAXN 100005
#define MAXK 1005

int prices[MAXN];
long long buy[MAXK], sell[MAXK];

int main()
{
    int N, K;
    scanf("%d %d", &N, &K);
    for (int i = 0; i < N; i++)
        scanf("%d", &prices[i]);

    // If K is large enough:
    // treat it as unlimited transactions
    if (K >= N / 2)
    {
        long long profit = 0;

        for (int i = 0; i < K; i++)
        {
            if (prices[i] > prices[i - 1])
                profit += prices[i] - prices[i - 1];

            printf("%lld", profit);
            return 0;
        }
    }

    // initialize : bought starts at -infinity and sell starts at 0
    for (int k = 0; k <= K; k++)
    {
        buy[k] = LLONG_MIN / 2;
        sell[k] = 0;
    }

    // you have to sell a stock before you buy another and vice versa holds too

    for (int i = 0; i < N; i++)
    {
        for (int k = 1; k <= K; k++)
        {
            // Holding state
            long long newBuy = sell[k - 1] - prices[i];
            /* to buy check if the differences between the value of stock you own in the previous
            day and the stock price on the current day are much better than your buying price  */
            if (newBuy > buy[k])
                buy[k] = newBuy;

            // Sold state
            long long newSell = buy[k] + prices[i];
            /* Check if the max profit after buying at kth transac plus the current price
            yields better (>) result than earlier  */
            if (newSell > sell[k])
                sell[k] = newSell;
        }
    }

    printf("%lld", sell[K]);
    // cuz the profit I earn is after I sell my stocks on Kth transac
    return 0;
}