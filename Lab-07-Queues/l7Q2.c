#include <stdio.h>

// ==========================================
// PILLAR 1: The Basic Queue Machine
// ==========================================
#define MAX 100005

char q[MAX];
int front = 0;
int rear = 0;

void push(char c) { q[rear++] = c; }
void pop() { front++; }
char get_front() { return q[front]; }
int is_empty() { return front == rear; }

// ==========================================
// PILLAR 2 & 3: Tally Counter & Driver
// ==========================================
int main()
{
    char str[MAX];
    scanf("%s", str); // Read the input string

    int freq[26] = {0}; // Our tally counter for 'a' to 'z'

    // Go through the stream one character at a time
    for (int i = 0; str[i] != '\0'; i++)
    {
        char c = str[i];

        // 1. Update the tally for this character
        freq[c - 'a']++;

        // 2. Put the character in the waiting room
        push(c);

        // 3. THE SWEEP: Kick out repeating characters from the front
        while (!is_empty() && freq[get_front() - 'a'] > 1)
        {
            pop();
        }

        // 4. Print the result for this step
        if (is_empty())
        {
            printf("-1 ");
        }
        else
        {
            printf("%c ", get_front());
        }
    }

    printf("\n");
    return 0;
}