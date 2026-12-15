#include "bird.h"

void bird_init(Bird *bird){
    bird->position.x = 100;
    bird->position.y = 300;
    bird->velocity = 0;
    bird->width = 30;
    bird->height = 30;
    bird->alive = true;
}

void bird_flap(Bird *bird){
    bird->velocity = -FLAP_SPEED;
}

void bird_update(Bird *bird, float dt){
    bird->velocity += GRAVITY * dt;
    if(bird->velocity > MAX_FALL_SPEED)
    {
        bird->velocity = MAX_FALL_SPEED;
    }
    bird->position.y += bird->velocity * dt;
}

bool bird_out_of_bounds(const Bird *bird)
{
    if(bird->position.y < 0)
    {
        return true; // hit the ceiling
    }
    if(bird->position.y + bird->height > SCREEN_HEIGHT)
    {
        return true; //hit the floor
    }
    return false;
}
Rectangle getBirdRectangle(Bird *bird)
{
    return (Rectangle){
        (int)bird->position.x,
        (int)bird->position.y,
        (int)bird->width,
        (int)bird->height
    };
}