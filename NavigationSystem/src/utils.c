#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/utils.h"

void utils_clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Reads one line; anything that does not fit in the buffer is discarded */
void utils_readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        printf("\nInput closed. Exiting without saving.\n");
        exit(EXIT_FAILURE);
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
    else utils_clearInputBuffer();
}

/* Accepts only a whole number that fits in an int (rejects e.g. "12abc") */
int utils_readInt(const char *prompt) {
    char line[32];
    while (1) {
        utils_readLine(prompt, line, sizeof(line));
        char *end;
        errno = 0;
        long value = strtol(line, &end, 10);
        if (end != line && *end == '\0' && errno == 0 &&
            value >= INT_MIN && value <= INT_MAX)
            return (int)value;
        printf("Invalid input. Please enter a whole number.\n");
    }
}
