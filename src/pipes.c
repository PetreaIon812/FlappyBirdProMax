#include "pipes.h"
#include <stdlib.h>
#include "raylib.h"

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

// pick a random height for the middle of the gap
// keeping thw whole gap inside the safe area.

static float random_gap_center(float gapSize)
{
    int minY= (int)(GAP_MARGIN + gapSize / 2);
    int maxY =(int)(SCREEN_HEIGHT - GAP_MARGIN - gapSize/2);
    return (float)GetRandomValue(minY, maxY);
}
void pipes_reset(PipePool *pool)
{
    for (int i = 0; i < pool->capacity; i++)
    {
        PipePair * pipe = &pool->pipes[i];
        pipe->x  = SCREEN_WIDTH + 1 * pool->spacing;
        pipe->width = PIPE_WIDTH;
        pipe->gapSize = PIPE_GAP;
        pipe->gapCenterY = random_gap_center(pipe->gapSize);
        pipe->scored = false;
        pipe->active = true;
    }
    pool->activeCount = pool->capacity;
}