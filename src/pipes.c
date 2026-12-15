#include "pipes.h"
#include <stdlib.h>

PipePool *pipes_create(int capacity)
{
    // allocate the poo struct itself
    PipePool *pool = malloc(sizeof(PipePool));
    if (pool == NULL)
    {
        return NULL;
    }

    // allocate the array of pipe pairs(all zeros)
    pool->pipes = calloc(capacity, sizeof(PipePair));
    if(pool->pipes == NULL)
    {
        free(pool);
        return NULL;
    }

    // fill in the rest
    pool->capacity = capacity;
    pool->activeCount = 0;
    pool->spacing = PIPE_SPACING;

    return pool;
}

void pipes_destroy(PipePool *pool)
{
    if(pool == NULL)
    {
        return;
    }
    free(pool->pipes);
    free(pool);
}