#ifndef INPUT_H
#define INPUT_H
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <string.h>
/* returns 1 for a valid command, 0 for EOF, -1 for invalid input. */
static int read_command(int *cmd, int *a, int *b)
{
    char line[256];
    if (!fgets(line, sizeof line, stdin)) { return 0; }
    if (!strchr(line, '\n') && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        return -1;
    }
    int values[3];
    int count = 0;
    char *p = line;
    while (*p) {
        while (isspace((unsigned char)*p)) { ++p; }
        if (!*p) { break; }
        if (count == 3) { return -1; }
        char *end;
        errno = 0;
        long v = strtol(p, &end, 10);
        if (end == p || errno || v < INT_MIN || v > INT_MAX ||
            (*end && !isspace((unsigned char)*end))) { return -1; }
        values[count++] = (int)v;
        p = end;
    }
    if (count == 1 && values[0] == 0) { *cmd = 0; return 1; }
    if (count == 3 && values[0] == 1 && values[1] > 0 && values[2] > 0) {
        *cmd = 1; *a = values[1]; *b = values[2]; return 1;
    }
    if (count == 2 && values[0] == 2 && values[1] > 0) {
        *cmd = 2; *a = values[1]; return 1;
    }
    return -1;
}
#endif
