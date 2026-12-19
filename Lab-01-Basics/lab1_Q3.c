/* Q3: The Text Analyzer

Description:
Write a program that accepts a sentence string and performs three distinct analyzes using
helper functions:
1. Word Count: Count total words (based on whitespace).
2. Vowel Count: Count total vowels (a, e, i, o, u).
3. Reverse: Print the reversed string. */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Helper functions
int countWords(const char *str)
{
    int count = 0;
    for (int i = 0; i < strlen(str); i++)
    {
        if (isspace(str[i]) && !isspace(str[i - 1]))
        {
            count++;
        }
    }
    return 1 + count;
    // since the last word needs to be counted
}

int countVowels(const char *str)
{
    int cnt = 0;
    for (int i = 0; i < strlen(str); i++)
    {
        char c = toupper(str[i]);
        if (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U')
        {
            cnt++;
        }
    }
    return cnt;
}

void reverseStr(char *str)
{
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j)
    {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main()
{
    char input[100];

    scanf("%[^\n]", input);
    //&input mustn't be used with %[] specifier

    /*  // Read up to 99 characters from standard input (stdin)
     fgets(input, sizeof(input), stdin);

     //Remove newline character at end if present
     input[strcspn(input, "\n")] = '\0';
  */
    int word_count = countWords(input);
    int vowel_count = countVowels(input);

    printf("Words: %d\nVowels: %d\nReversed: ", word_count, vowel_count);
    reverseStr(input);
    printf("%s\n", input);

    return 0;
}