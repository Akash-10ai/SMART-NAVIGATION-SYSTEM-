#ifndef UTILS_H
#define UTILS_H

/* Error Handling requirement: robust input validation helpers */
int  utils_readInt(const char *prompt);
void utils_readLine(const char *prompt, char *buffer, int size);
void utils_clearInputBuffer(void);

#endif
