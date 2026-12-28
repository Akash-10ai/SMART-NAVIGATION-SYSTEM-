#include <stdio.h>
#include <string.h>
#include "../include/utils.h"

void utils_clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int utils_readInt(const char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            utils_clearInputBuffer();
            return value;
        }
        printf("Invalid input. Please enter a whole number.\n");
        utils_clearInputBuffer();
    }
}

void utils_readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
    } else {
        buffer[0] = '\0';
    }
}
