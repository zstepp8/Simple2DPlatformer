#include <SDL.h>
#include "SDL_image.h"
#include <stdio.h>

#define GRAVITY 2
#define JUMP_HEIGHT 20
#define CHAR_HEIGHT 50
#define CHAR_WIDTH 25
#define WINDOW_HEIGHT 600
#define WINDOW_WIDTH 800
#define TILESIZE 25
#define GROUNDLAYERS 6
#define TOPGROUNDTILE 1
#define FILLERGROUNDTILE 9
#define TOPICETILE 53
#define FILLERICETILE 61
#define SPEED 10

void loadTiles(SDL_Rect[64]);
void displayMainScreen(SDL_Rect tileStartRects[64], SDL_Renderer *r, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY);
void loadLevelOne(SDL_Rect tileStartRects[64], SDL_Renderer *r, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY);


int main(int argc, char *argv[])
{
	int FPS = 30; // did some frames per second math in my SDL_DELAY
	int aPressed = 0, dPressed = 0;
	int currAnimationFrame = 0;
	SDL_RendererFlip flip = SDL_FLIP_HORIZONTAL;
	float gravity = GRAVITY;
	int jumping = 0;
	float globalX = 0, globalY = 0;
	float charYVel = 0, charYAccel = 0;
	SDL_Window *w;
	SDL_Renderer *r;
	SDL_Surface *s;
	SDL_Texture *t;
	SDL_Event event;

	//init
	if((SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER|SDL_INIT_AUDIO) != 0))
	{
		printf("Error in initialization");
		exit(-1);
	}
	atexit(SDL_Quit);
	
	//Creates the window and renderer
	SDL_CreateWindowAndRenderer(WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN, &w, &r);
	SDL_SetRenderDrawColor(r, 135, 206, 235, 255);
	//Creates source and destination rectangles for my image
	SDL_Rect srcrect;
	srcrect.x = 0; srcrect.y = 0; srcrect.h = CHAR_HEIGHT; srcrect.w = CHAR_WIDTH;
	SDL_Rect charHitbox;
	charHitbox.x = (WINDOW_WIDTH / 2) - (CHAR_WIDTH / 2); charHitbox.y = (WINDOW_HEIGHT) - (TILESIZE * (GROUNDLAYERS+1)) - (CHAR_HEIGHT); charHitbox.h = CHAR_HEIGHT; charHitbox.w = CHAR_WIDTH;
	int charAngle = 0;

	//Loads in the image using the SDL_image library
	s = IMG_Load("SpriteSheet.png");
	//Swaps it in for a texture
	t = SDL_CreateTextureFromSurface(r, s);
	SDL_Rect CharacterAnimations[8];
	for(int i = 0; i < 8; i++)
	{
		SDL_Rect a;
		a.x = i*CHAR_WIDTH;
		a.y = 0;
		a.w = CHAR_WIDTH;
		a.h = CHAR_HEIGHT;
		CharacterAnimations[i] = a;
	}

	SDL_Rect tileStartRects[64];
	loadTiles(tileStartRects);

	SDL_Surface *currSurface;
        SDL_Texture *currTile;
        currSurface = IMG_Load("Grassy-World-TileSet.png");
	currTile = SDL_CreateTextureFromSurface(r, currSurface);

	while(1)
	{
		SDL_RenderPresent(r); //show everything from the last iteration
		SDL_Delay(1000/FPS); // Delay with FPS math
		SDL_RenderClear(r);

		SDL_RenderCopyEx(r, t, &CharacterAnimations[currAnimationFrame], &charHitbox, charAngle, NULL, flip);

		displayMainScreen(tileStartRects, r, currTile, TOPGROUNDTILE, FILLERGROUNDTILE, globalX, globalY);

		//Event handler
		while(SDL_PollEvent(&event) > 0)
		{
			switch(event.type)
			{
				case SDL_QUIT: // just quits
					exit(0);
					break;
				case SDL_MOUSEBUTTONDOWN:
					if(gravity == 1)
					{
						gravity = 2;
					}
					else
					{
						gravity = 1;
					}
					break;
				case SDL_KEYDOWN:
					if(event.key.keysym.sym == SDLK_w || event.key.keysym.sym == SDLK_SPACE)
					{
						if(!jumping)
						{
							jumping = 1;
							charYVel = -JUMP_HEIGHT;
							charYAccel = gravity;
						}
					}
					if(event.key.keysym.sym == SDLK_a)
                                        {
						aPressed = 1;
                                        }
					if(event.key.keysym.sym == SDLK_s)
                                        {
                                                printf("s was pressed\n");
                                        }
					if(event.key.keysym.sym == SDLK_d)
                                        {
						dPressed = 1;
                                        }
					break;
				case SDL_KEYUP:
					if(event.key.keysym.sym == SDLK_w)
                                        {
                                                printf("Jump!\n");
                                        }
                                        if(event.key.keysym.sym == SDLK_a)
                                        {
                                                aPressed = 0;
                                                printf("Move Left; x=%f\n", globalX);
                                        }
                                        if(event.key.keysym.sym == SDLK_s)
                                        {
                                                printf("s was pressed\n");
                                        }
                                        if(event.key.keysym.sym == SDLK_d)
                                        {
                                                dPressed = 0;
                                                printf("Move Right; x=%f\n", globalX);
                                        }
					break;
			}
		}
		if(dPressed && !aPressed)
		{
			globalX -= SPEED;
			//insert walking animation
			currAnimationFrame++;
			flip = SDL_FLIP_NONE;
		}
		else if(aPressed && !dPressed)
		{
			globalX += SPEED;
			//insert walking animation
			currAnimationFrame++;
			flip = SDL_FLIP_HORIZONTAL;
		}
		else
		{
			//stop walking animation
			currAnimationFrame = 0;
		}
		if(currAnimationFrame > 7)
		{
			currAnimationFrame = 0;
		}

		charYVel += charYAccel;
		charHitbox.y += charYVel;
		if(charHitbox.y >= WINDOW_HEIGHT - ((GROUNDLAYERS + 1) * TILESIZE) - CHAR_HEIGHT)
		{
			charYVel = 0;
			charYAccel = 0;
			jumping = 0;
			charHitbox.y = WINDOW_HEIGHT - ((GROUNDLAYERS + 1) * TILESIZE) - CHAR_HEIGHT;
		}
	}
}

void loadTiles(SDL_Rect tileArray[64])
{
	int index = 0;
	int x = 0, y = 0;
	for(int i = 0; i < 8; i++)
	{
		for(int j = 0; j < 8; j++)
		{
			SDL_Rect r;
			r.x = x;
			r.y = y;
			r.w = 128/8;
			r.h = 128/8;
			tileArray[index] = r;
			x += 16;
			index++;
		}
		x = 0;
		y += 16;
	}
}

void displayMainScreen(SDL_Rect tileStartRects[64], SDL_Renderer *r, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY)
{
	for(int i = 0; i < WINDOW_WIDTH / TILESIZE; i++)
        {
                SDL_Rect destRect;
                destRect.x = i*TILESIZE + globalX;
                destRect.y = WINDOW_HEIGHT-TILESIZE * (GROUNDLAYERS + 1);
                destRect.w = TILESIZE;
                destRect.h = TILESIZE;
                SDL_RenderCopy(r, currTile, &tileStartRects[tile1], &destRect);
        }
        for(int j = 1; j <= GROUNDLAYERS; j++)
        {
                for(int i = 0; i < WINDOW_WIDTH / TILESIZE; i++)
                {
                        SDL_Rect destRect;
                        destRect.x = i*TILESIZE + globalX;
                        destRect.y = WINDOW_HEIGHT-TILESIZE * j;
                        destRect.w = TILESIZE;
                        destRect.h = TILESIZE;
                        SDL_RenderCopy(r, currTile, &tileStartRects[tile2], &destRect);
                }
        }
}

void loadLevelOne(SDL_Rect tileStartRects[64], SDL_Renderer *r, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY)
{

}
