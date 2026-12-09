#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <string.h>
#include "input.h"

int readInteger(const char *prompt, int *result)
{
    char buffer[100];
    char *end;
    long value;

    while (1)
    {
        printf("%s", prompt);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            return 0;
        }

        // Check whether the complete input line was read
        if (strchr(buffer, '\n') == NULL && !feof(stdin))
        {
            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            if (ch == EOF && ferror(stdin))
            {
                return 0;
            }

            printf("Input too long. Try again.\n");
            continue;
        }

        errno = 0;

        // Convert the input string into a number
        value = strtol(buffer, &end, 10);

        // Check whether any digits were found
        if (buffer == end)
        {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        // Skip spaces after the number
        while (isspace((unsigned char)*end))
        {
            end++;
        }

        // Reject letters, symbols, decimals and overflow
        if (*end != '\0' || errno == ERANGE ||
            value < INT_MIN || value > INT_MAX)
        {
            printf("Invalid input. Enter a valid integer.\n");
            continue;
        }

        // Store the validated integer
        *result = (int)value;

        return 1;
    }
}