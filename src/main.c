/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/

*/

#include "raylib.h"
#include "game.h"
#include "bird.h"
#include <stdlib.h>
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir

int main ()
{
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(800, 600, "Flappy Bird");

	//Create the game on the heap
	Game *game = calloc(1, sizeof(Game));
	if(game == NULL){
		CloseWindow();
		return 1;
	}

	//Starting values for the bird
	game->state = STATE_READY;
	bird_init(&game->bird);

	// Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
	SearchAndSetResourceDir("resources");

	// Load a texture from the resources directory
	
	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		// UPDATE
		float dt = GetFrameTime();

		switch (game->state)
		{
			case STATE_READY:
			if(IsKeyPressed(KEY_SPACE))
			{
				game->state = STATE_PLAYING;
				bird_flap(&game->bird);
			}
			break;

			case STATE_PLAYING:
			if(IsKeyPressed(KEY_SPACE))
			{
				bird_flap(&game->bird);
			}
			if(IsKeyPressed(KEY_P))
			{
				game->state = STATE_PAUSED;
			}
			bird_update(&game->bird, dt);
			if(bird_out_of_bounds(&game->bird))
			{
				game->bird.alive = false;
				game->state = STATE_GAME_OVER;
			}
			break;

			case STATE_PAUSED:
			if(IsKeyPressed(KEY_P))
			{
				game->state = STATE_PLAYING;
			}
			break;

			case STATE_GAME_OVER:
				if(IsKeyPressed(KEY_SPACE))
				{
					bird_init(&game->bird);
					game->state = STATE_READY;
				}
			break;
		}
		// drawing
		BeginDrawing();

		// Setup the back buffer for drawing (clear color and depth buffers)
		ClearBackground(BLACK);

		//Draw the bird
		DrawRectangle((int)game->bird.position.x, (int)game->bird.position.y,
	(int)game->bird.width, (int)game->bird.height, YELLOW);

		// draw some text using the default font
		int textWidth = MeasureText("Press SPACE to start", 20);
		DrawText("Press SPACE to start", (800- textWidth) / 2, (600 - 20) / 2,20,WHITE);

		// draw our texture to the screen
		
		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();
	}

	// cleanup
	// unload our texture so it can be cleaned up

	free(game);

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}
