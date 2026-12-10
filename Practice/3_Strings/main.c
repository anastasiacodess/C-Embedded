/*
 * Practical work "Strings", variant 8: count the vowels in a string.
 *
 * The user enters a line of English text. The program counts the vowels
 * a, e, i, o, u (upper and lower case) with its own loop over the characters
 * and prints the result. Cyrillic is not processed (task allows ASCII only).
 */
#include <stdio.h>

#define MAX_LEN 256

static int is_vowel(char c)
{
    if (c >= 'A' && c <= 'Z')
        c = (char)(c - 'A' + 'a');          /* to lower case without tolower() */
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

static int count_vowels(const char *s)
{
    int count = 0;
    for (int i = 0; s[i] != '\0' && s[i] != '\n'; i++)
    {
        if (is_vowel(s[i]))
            count++;
    }
    return count;
}

int main(void)
{
    char line[MAX_LEN];

    printf("Variant 8: count the vowels (a, e, i, o, u) in a string\n");
    printf("Enter a string (empty line to exit):\n");

    while (1)
    {
        printf("> ");
        if (fgets(line, sizeof(line), stdin) == NULL || line[0] == '\n')
            break;
        printf("Number of vowels: %d\n", count_vowels(line));
    }
    return 0;
}
