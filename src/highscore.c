#include "highscore.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

//scores above this are treated as a malformed file
#define HIGHSCORE_MAX 1000000000

int highscore_load(const char *path)
{
    if(path == NULL)
    {
        return 0;
    }

    FILE *file = fopen(path, "r");
    if(file == NULL)
    {
        return 0; //missing file: first run, or the file is not readable
    }

    char line[64];
    if(fgets(line, sizeof(line), file) == NULL)
    {
        fclose(file);
        return 0; //empty file
    }
    fclose(file);

    errno = 0;
    char *end = NULL;
    long value = strtol(line, &end, 10);

    //no digits at all ("", "abc") is malformed
    if(end == line)
    {
        return 0;
    }

    //overflow, negative or absurd values are malformed
    if(errno == ERANGE || value < 0 || value > HIGHSCORE_MAX)
    {
        return 0;
    }

    //only whitespace may follow the number ("12abc" is malformed)
    while(*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
    {
        end++;
    }
    if(*end != '\0')
    {
        return 0;
    }

    return (int)value;
}

bool highscore_save(const char *path, int score)
{
    if(path == NULL || score < 0)
    {
        return false;
    }

    FILE *file = fopen(path, "w");
    if(file == NULL)
    {
        return false; //not writable: keep playing without persistence
    }

    bool saved = fprintf(file, "%d\n", score) > 0;
    if(fclose(file) != 0)
    {
        saved = false; //flush/close failed, treat as not saved
    }

    return saved;
}
