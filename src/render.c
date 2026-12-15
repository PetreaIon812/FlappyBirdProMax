#include "render.h"
void draw_centered_text(const char *text, int y, int fontSize , Color color)
{
    int textWidth = MeasureText(text, fontSize);
    DrawText(text, (SCREEN_WIDTH - textWidth)/2, y, fontSize, color);
}

void render_game(const Game *game)
{
    ClearBackground(BLACK);

    //draw the pipes
    for(int i = 0; i< game->pipes->activeCount; i++)
    {
        const PipePair *pipe =&game->pipes->pipes[i];
        float gapTop = pipe->gapCenterY - pipe->gapSize /2;
        float gapBottom = pipe->gapCenterY + pipe->gapSize /2;

        // top pipe:from the top of the screen down to the gap
        DrawRectangle((int)pipe->x, 0, (int)pipe->width, (int)gapTop, GREEN);
        // bottom pipe: from the gap down to the bottom of the screen
        DrawRectangle((int)pipe->x, (int)gapBottom, (int)pipe->width,(int)(SCREEN_HEIGHT - gapBottom), GREEN);
    }

    //Draw the bird
    DrawRectangle((int)game->bird.position.x, (int)game->bird.position.y,
(int)game->bird.width, (int)game->bird.height, YELLOW);

// DRAW THE TEXT FOR THR CURRENT STATE
switch (game->state)
{
    case STATE_READY:
    draw_centered_text("Press SPACE to start", 250, 20, WHITE);
    draw_centered_text(TextFormat("BEST: %d", game->bestScore), 285, 20, LIGHTGRAY);
    break;

    case STATE_PLAYING:
    draw_centered_text(TextFormat("%d", game->score), 40, 40, WHITE);
    draw_centered_text(TextFormat("BEST: %d", game->bestScore), 85, 20, LIGHTGRAY);
    break;

    case STATE_PAUSED:
    draw_centered_text("PAUSED", 230, 40, WHITE);
    draw_centered_text("Press P to continue", 290, 20, WHITE);
    break;

    case STATE_GAME_OVER:
    draw_centered_text("GAME OVER", 200, 40, RED);
    draw_centered_text(TextFormat("SCORE: %d", game->score), 250, 24, WHITE);
    draw_centered_text(TextFormat("BEST: %d", game->bestScore), 280, 24, LIGHTGRAY);
    draw_centered_text("Press SPACE to restart", 330, 20, WHITE);
    break;
}
}