// String compression question:

#include <stdio.h>
#include <string.h>

int main()
{
    char s[1000], res[2000];
    scanf("%s", s);

    int n = strlen(s);
    int k = 0; // index for our result string

    for (int i = 0; i < n; i++)
    {
        int count = 1;

        // While the next character is the same, increment count and move i
        while (i < n - 1 && s[i] == s[i + 1])
        {
            count++;
            i++;
        }

        // Add the character to result
        res[k++] = s[i];

        // Convert count to characters (The '0' trick)
        // This works for counts 1-9. For larger counts, use sprintf.
        if (count < 10)
        {
            res[k++] = count + '0';
        }
        else
        {
            k += sprintf(&res[k], "%d", count);
        }
    }
    res[k] = '\0'; // End the string

    // Final check: print compressed only if it's shorter
    if (strlen(res) < n)
    {
        printf("%s", res);
    }
    else
    {
        printf("%s", s);
    }

    return 0;
}