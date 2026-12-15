#ifndef GAME_H
#define GAME_H
#include <stdbool.h>
#define GRAVITY 1200.0f
#define FLAP_SPEED 400.0f
#define MAX_FALL_SPEED 600.0f
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PIPE_CAPACITY 5
#define PIPE_WIDTH 70.0f
#define PIPE_GAP 170.0f
#define PIPE_SPACING 280.0f
#define PIPE_SPEED 180.0f
#define GAP_MARGIN 80.0f
#define SCORE_ZONE_WIDTH 10.0f
#include <raylib.h>
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    Vec2 position;
    float velocity;
    float width;
    float height;
    bool alive;
}Bird;

typedef struct {
    float x;
    float gapCenterY;
    float gapSize;
    float width;
    bool scored;
    bool active;
    Rectangle topPipe;
    Rectangle bottomPipe;
    Rectangle scoreRectangle;
}PipePair;

typedef enum{
    STATE_READY,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER
}GameState;

typedef struct{
    PipePair *pipes;
    int capacity;
    int activeCount;
    float spacing;
}PipePool;

typedef struct {
    GameState state;
    Bird bird;
    PipePool *pipes;
    int score;
    int bestScore;
    float pipeSpeed;
    float accumulator;
}Game;


#endif