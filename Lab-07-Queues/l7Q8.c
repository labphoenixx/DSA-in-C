#include <stdio.h>

#define MAX_Q 10005
#define MAX_LEN 30

// 1. custom queue for strings
char q[MAX_Q][MAX_LEN];
int q_front = 0;
int q_rear = 0;
int q_size = 0;

// copy a string and append a new char
void make_next(char *dest, char *src, char append_char)
{
    int i = 0;
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }

    dest[i] = append_char;
    dest[i + 1] = '\0';
}

// Queue ops

void push(char *str)
{
    make_next(q[q_rear], str, '\0'); // Appending '\0' just acts as a pure copy

    q_rear = (q_rear + 1) % MAX_Q;
    q_size++;
}

void pop()
{
    if (q_size > 0)
    {
        q_front = (q_front + 1) % MAX_Q;
        q_size--;
    }
}

char *front()
{
    return q[q_front];
}

int size()
{
    return q_size;
}

int main()
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    // Start the sequence by pushing "1" into the queue
    push("1");

    // We need to generate N numbers, so we loop exactly N times
    for (int i = 0; i < n; i++)
    {
        // 1. Get the current binary string from the front of the queue
        char curr[MAX_LEN];
        make_next(curr, front(), '\0'); // Pure copy
        pop();

        // 2. Print it
        printf("%s ", curr);

        // 3. Generate the next two numbers and push them
        char next0[MAX_LEN];
        char next1[MAX_LEN];

        make_next(next0, curr, '0'); // Appends '0' -> e.g., "1" becomes "10"
        make_next(next1, curr, '1'); // Appends '1' -> e.g., "1" becomes "11"

        push(next0);
        push(next1);
    }

    printf("\n");
    return 0;
}