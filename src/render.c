#include "render.h"
void draw_centered_text(const char *text, int y, int fontSize , Color color)
{
    int textWidth = MeasureText(text, fontSize);
    DrawText(text, (SCREEN_WIDTH - textWidth)/2, y, fontSize, color);
}

void render_game(const Game *game)
{
    ClearBackground(BLACK);

    //Draw the bird
    DrawRectangle((int)game->bird.position.x, (int)game->bird.position.y,
(int)game->bird.width, (int)game->bird.height, YELLOW);

// DRAW THE TEXT FOR THR CURRENT STATE
switch (game->state)
{
    case STATE_READY:
    draw_centered_text("Press SPACE to start", 250, 20, WHITE);
    break;

    case STATE_PLAYING:
    break;

    case STATE_PAUSED:
    draw_centered_text("PAUSED", 230, 40, WHITE);
    draw_centered_text("Press P to continue", 290, 20, WHITE);
    break;

    case STATE_GAME_OVER:
    draw_centered_text("GAME OVER", 230, 40, RED);
    draw_centered_text("Press SPACE to restart", 290, 20, WHITE);
    break;
}
}