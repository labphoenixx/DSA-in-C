#include <stdio.h>

#define MAX_SIZE 100000

// 1. Custom Double-Ended Queue (Deque) Implementation
// Using a large array makes it incredibly easy to write from memory.
typedef struct
{
    int data[MAX_SIZE];
    int front;
    int rear;
} Deque;

void initDeque(Deque *dq)
{
    dq->front = 0;
    dq->rear = -1;
}

int isEmpty(Deque *dq)
{
    return dq->front > dq->rear;
}

void push_back(Deque *dq, int val)
{
    dq->rear++;
    dq->data[dq->rear] = val;
}

void pop_back(Deque *dq)
{
    dq->rear--;
}

void pop_front(Deque *dq)
{
    dq->front++;
}

int get_front(Deque *dq)
{
    return dq->data[dq->front];
}

int get_back(Deque *dq)
{
    return dq->data[dq->rear];
}

// 2. Main Logic
int main()
{
    int n, k;
    scanf("%d %d", &n, &k);

    int arr[MAX_SIZE];
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    Deque dq;
    initDeque(&dq);

    for (int i = 0; i < n; i++)
    {
        // STEP 1: Remove indices that are out of the current window bounds
        // The current window ends at 'i', so it starts at 'i - k + 1'.
        // Anything less than or equal to 'i - k' is dead to us.
        while (!isEmpty(&dq) && get_front(&dq) <= i - k)
        {
            pop_front(&dq);
        }

        // STEP 2: Maintain strictly decreasing order in the deque
        // If the current element is greater than the elements at the back
        // of the deque, those smaller elements can NEVER be the maximum again.
        // We pop them out to save time.
        while (!isEmpty(&dq) && arr[get_back(&dq)] <= arr[i])
        {
            pop_back(&dq);
        }

        // STEP 3: Add the current element's INDEX to the back
        push_back(&dq, i);

        // STEP 4: Print the maximum once the first window of size K is formed
        if (i >= k - 1)
        {
            printf("%d ", arr[get_front(&dq)]);
        }
    }
    printf("\n");

    return 0;
}