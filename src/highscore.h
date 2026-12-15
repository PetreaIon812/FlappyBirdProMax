#ifndef HIGHSCORE_H
#define HIGHSCORE_H

#include <stdbool.h>

//loads the best score from path
//returns 0 if the file is missing or malformed, so a bad file never breaks the game
int highscore_load(const char *path);

//saves the best score to path
//returns false if the file could not be written, the game keeps running either way
bool highscore_save(const char *path, int score);

#endif
