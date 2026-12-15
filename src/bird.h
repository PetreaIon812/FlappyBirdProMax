#ifndef BIRD_H
#define BIRD_H
#include "game.h"
void bird_init(Bird *bird);
void bird_flap(Bird *bird);
void bird_update(Bird *bird, float dt);
bool bird_out_of_bounds(const Bird *bird);
Rectangle getBirdRectangle(Bird *bird);

#endif