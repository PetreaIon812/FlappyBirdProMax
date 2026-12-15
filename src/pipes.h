#ifndef PIPES_H
#define PIPES_H
#include "game.h"

PipePool *pipes_create(int capacity);
void pipes_destroy(PipePool *pool);
void pipes_reset(PipePool *pool);
void pipes_update(PipePool *pool, float speed, float dt);
//if isTop == 1 then we are calculating for top pipe
//if isTop == 0 then we are calulating for bottom pipe
Rectangle getPipeRectangle(PipePair *pipe,int isTop);
bool checkBirdCollisionWithPipes(PipePool *pool,Rectangle bird);
//rectangle used to detect when the bird passes a pipe and earns a point
Rectangle getScoreRectangle(PipePair *pipe);
bool checkBirdScoreWithPipes(PipePool *pool,Rectangle bird);


#endif