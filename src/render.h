#ifndef RENDER_H
#define RENDER_H
#include "raylib.h"
#include "game.h"

void draw_centered_text(const char *text, int y, int fontSize, Color color);
void render_game(const Game *game);

#endif 