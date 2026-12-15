#ifndef PIPES_H
#define PIPES_H
#include "game.h"

PipePool *pipes_create(int capacity);
void pipes_destroy(PipePool *pool);
void pipes_reset(PipePool *pool);
void pipes_update(PipePool *pool, float speed, float dt);

#endif