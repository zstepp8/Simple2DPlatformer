#include <SDL.h>
#include "SDL_image.h"
#include <stdio.h>

#define GRAVITY .5
#define JUMP_HEIGHT 10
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
#define SPEED 5
#define NUMBLOCKS 1000
#define TERMINALVELOCITY 10

void loadTiles(SDL_Rect[NUMBLOCKS]);
int displayMainScreen(SDL_Rect tileStartRects[NUMBLOCKS], SDL_Renderer *r, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY, SDL_Rect tileDestRects[NUMBLOCKS]);
int loadLevelOne(SDL_Rect tileStartRects[NUMBLOCKS], SDL_Renderer *r, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY, SDL_Rect tileDestRects[NUMBLOCKS]);
void checkPlayerCollision(SDL_Rect &playerHitbox, SDL_Rect blockHitbox, int &left, int &right, int &down, int &up);

int main(int argc, char *argv[])
{
	int FPS = 60; // did some frames per second math in my SDL_DELAY
	int aPressed = 0, dPressed = 0;
	int currAnimationFrame = 0;
	int canMoveUp = 0, canMoveDown = 0, canMoveRight = 0, canMoveLeft = 0; // define some booleans

	SDL_RendererFlip flip = SDL_FLIP_HORIZONTAL;
	float gravity = GRAVITY;
	int jumping = 0;
	int numBlocksDrawn = 0;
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
	charHitbox.x = 375; charHitbox.y = (WINDOW_HEIGHT) - (TILESIZE * (GROUNDLAYERS+1)) - (CHAR_HEIGHT); charHitbox.h = CHAR_HEIGHT; charHitbox.w = CHAR_WIDTH;
	printf("%d, %d\n", charHitbox.x, charHitbox.y);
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

	SDL_Rect tileStartRects[NUMBLOCKS];
	loadTiles(tileStartRects);

	SDL_Rect tileDestRects[NUMBLOCKS];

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
//		SDL_RenderCopyEx(
		numBlocksDrawn = loadLevelOne(tileStartRects, r, currTile, TOPGROUNDTILE, FILLERGROUNDTILE, globalX, globalY, tileDestRects);

		//hitbox visualizer
/*		SDL_SetRenderDrawColor(r, 255, 0, 0, 0);
		SDL_RenderDrawRect(r, &charHitbox);
		SDL_SetRenderDrawColor(r, 0, 255, 0, 0);
		for(int i = 0; i < numBlocksDrawn; i++)
		{
			SDL_RenderDrawRect(r, &tileDestRects[i]);
		}
		SDL_SetRenderDrawColor(r, 135, 206, 235, 255);
*/
		//handle collisions
		canMoveRight = 1; canMoveLeft = 1; canMoveUp = 1; canMoveDown = 1;
		for(int i = 0; i < numBlocksDrawn; i++)
		{
			checkPlayerCollision(charHitbox, tileDestRects[i], canMoveLeft, canMoveRight, canMoveDown, canMoveUp);
		}


		//Event handler
		while(SDL_PollEvent(&event) > 0)
		{
			switch(event.type)
			{
				case SDL_QUIT: // just quits
					exit(0);
					break;
				case SDL_MOUSEBUTTONDOWN:
					if(gravity != GRAVITY)
					{
						gravity = GRAVITY;
					}
					else
					{
						gravity = GRAVITY / 2;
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
                                                
                                        }
					if(event.key.keysym.sym == SDLK_d)
                                        {
						dPressed = 1;
                                        }
					break;
				case SDL_KEYUP:
					if(event.key.keysym.sym == SDLK_w)
                                        {
                                        }
                                        if(event.key.keysym.sym == SDLK_a)
                                        {
                                                aPressed = 0;
                                        }
                                        if(event.key.keysym.sym == SDLK_s)
                                        {
                                        }
                                        if(event.key.keysym.sym == SDLK_d)
                                        {
                                                dPressed = 0;
                                        }
					break;
			}
		}
		if(dPressed && !aPressed && canMoveRight)
		{
			globalX -= SPEED;
			//insert walking animation
			currAnimationFrame++;
			flip = SDL_FLIP_NONE;
		}
		else if(aPressed && !dPressed && canMoveLeft)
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

		if(!canMoveUp)
		{
			charYVel = 0;
			charYAccel = 0;
		}
		if(!canMoveDown && charYVel >= 0)
		{
			charYVel = 0;
			charYAccel = 0;
			jumping = 0;
		}
		else
		{
			charYAccel = gravity;
			jumping = 1;
		}

		charYVel += charYAccel;
		if(charYVel >= TERMINALVELOCITY)
		{
			charYVel = TERMINALVELOCITY;
		} 
		charHitbox.y += charYVel;
		if(charHitbox.y >= WINDOW_HEIGHT)
		{
			globalX = 0;
			charHitbox.y = 0;
		}
/*		if(charHitbox.y >= WINDOW_HEIGHT - ((GROUNDLAYERS + 1) * TILESIZE) - CHAR_HEIGHT)
		{
			charYVel = 0;
			charYAccel = 0;
			jumping = 0;
			charHitbox.y = WINDOW_HEIGHT - ((GROUNDLAYERS + 1) * TILESIZE) - CHAR_HEIGHT;
		}*/
	}
}

void checkPlayerCollision(SDL_Rect &playerHitbox, SDL_Rect blockHitbox, int &left, int &right, int &down, int &up)
{
	//cant move right
	if(playerHitbox.x + playerHitbox.w >= blockHitbox.x && playerHitbox.x + playerHitbox.w <= blockHitbox.x + blockHitbox.w) 
	{
		if((blockHitbox.y > playerHitbox.y && blockHitbox.y < playerHitbox.y + playerHitbox.h) || (blockHitbox.y + blockHitbox.h < playerHitbox.y + playerHitbox.h && blockHitbox.y + blockHitbox.h > playerHitbox.y))
		{
			//collision detected
			right = 0;
//			playerHitbox.x = blockHitbox.x - playerHitbox.w;

		}
	}
	//cant move left
	if(playerHitbox.x >= blockHitbox.x && playerHitbox.x <= blockHitbox.x + blockHitbox.w) 
        {
                if((blockHitbox.y > playerHitbox.y && blockHitbox.y < playerHitbox.y + playerHitbox.h) || (blockHitbox.y + blockHitbox.h < playerHitbox.y + playerHitbox.h && blockHitbox.y + blockHitbox.h > playerHitbox.y))
                {
                        //collision detected
                        left = 0;
//			playerHitbox.x = blockHitbox.x + blockHitbox.w;
                }
        }
	//cant move down
	if(playerHitbox.y + playerHitbox.h >= blockHitbox.y && playerHitbox.y + playerHitbox.h <= blockHitbox.y + 10)
	{
		if((blockHitbox.x >= playerHitbox.x && blockHitbox.x <= playerHitbox.x + playerHitbox.w) || (blockHitbox.x + blockHitbox.w >= playerHitbox.x && blockHitbox.x + blockHitbox.w <= playerHitbox.x + playerHitbox.w))
		{
			//collision detected
			down = 0;
			playerHitbox.y = blockHitbox.y - playerHitbox.h;
		}
	}

	//cant move up
        if(playerHitbox.y <= blockHitbox.y + blockHitbox.h && playerHitbox.y >= blockHitbox.y)
        {
                if((blockHitbox.x > playerHitbox.x && blockHitbox.x < playerHitbox.x + playerHitbox.w) || (blockHitbox.x + blockHitbox.w > playerHitbox.x && blockHitbox.x + blockHitbox.w < playerHitbox.x + playerHitbox.w))
                {
                        //collision detected
                        up = 0;
//			playerHitbox.y = blockHitbox.y + blockHitbox.h;
                }
        }
}

void loadTiles(SDL_Rect tileArray[NUMBLOCKS])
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
	SDL_Rect r2;
	r2.x = 0;
	r2.y = 0;
	r2.w = 128/8;
	r2.h = 128/8;
	tileArray[64] = r2;
}

//a function solely for testing purposes
int displayMainScreen(SDL_Rect tileStartRects[NUMBLOCKS], SDL_Renderer *r, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY, SDL_Rect tileDestRects[NUMBLOCKS])
{
	int index = 0; 
	for(int i = 0; i < WINDOW_WIDTH / TILESIZE; i++)
        {
                SDL_Rect destRect;
                destRect.x = i*TILESIZE + globalX;
                destRect.y = WINDOW_HEIGHT-TILESIZE * (GROUNDLAYERS + 1);
                destRect.w = TILESIZE;
                destRect.h = TILESIZE;
                SDL_RenderCopy(r, currTile, &tileStartRects[tile1], &destRect);
        	tileDestRects[index] = destRect;
		index++;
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
	SDL_Rect destRect;
	destRect.x = 300 + globalX;
	destRect.y = 350;
	destRect.w = TILESIZE;
	destRect.h = TILESIZE;
	SDL_RenderCopy(r, currTile, &tileStartRects[64], &destRect);
	tileDestRects[index] = destRect;
	index++;
	
        destRect.x = 400 + globalX;
        destRect.y = 300;
        destRect.w = TILESIZE;
        destRect.h = TILESIZE;
        SDL_RenderCopy(r, currTile, &tileStartRects[64], &destRect);
        tileDestRects[index] = destRect;
        index++;

        destRect.x = 500 + globalX;
        destRect.y = 200;
        destRect.w = TILESIZE;
        destRect.h = TILESIZE;
        SDL_RenderCopy(r, currTile, &tileStartRects[64], &destRect);
        tileDestRects[index] = destRect;
        index++;

        destRect.x = 600 + globalX;
        destRect.y = 375;
        destRect.w = TILESIZE;
        destRect.h = TILESIZE;
        SDL_RenderCopy(r, currTile, &tileStartRects[64], &destRect);
        tileDestRects[index] = destRect;
        index++;
	return index;
}

int loadLevelOne(SDL_Rect tileStartRects[NUMBLOCKS], SDL_Renderer *renderer, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY, SDL_Rect tileDestRects[NUMBLOCKS])
{
	int index = 0, destIndex = 0;
	int plat1Width = 10;

	//render in first platform of blocks
	SDL_Rect r; // GRASSY BLOCK LEFT
	r.x = 0;
	r.y = 0;
	r.w = 16;
	r.h = 16;
	tileStartRects[index] = r;
	index++;

	SDL_Rect r2; // GRASSY BLOCK CENTER
        r2.x = 16;
        r2.y = 0;
        r2.w = 16;
        r2.h = 16;

	SDL_Rect dirt; // DIRT BLOCK
       	dirt.x = 16;
        dirt.y = 16;
        dirt.w = 16;
        dirt.h = 16;

	

	for(int i = 0; i < plat1Width - 2; i++)
	{
		tileStartRects[index] = r2;
		index++;
	}

        r.x = 32;
        r.y = 0;
        r.w = 16;
        r.h = 16;
        tileStartRects[index] = r;
        index++;

	for(int i = 0; i < plat1Width; i++)
	{
		SDL_Rect d;
		d.x = 300 + (i * TILESIZE) + globalX;
		d.y = 500;
		d.w = TILESIZE;
		d.h = TILESIZE;
		tileDestRects[destIndex] = d;
		destIndex++;
	}

	//template for adding platform, adds in 5 blocks with the default middle block texture
	for(int i = 0; i < 5; i++)
        {
                SDL_Rect d;
                d.x = 800 + (i * TILESIZE) + globalX;
                d.y = 300;
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = r2;
		index++;
		destIndex++;
        }

	for(int i = 0; i < 2; i++)
        {
                SDL_Rect d;
                d.x = 1000 + (i * TILESIZE) + globalX;
                d.y = 150;
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = r2;
                index++;
                destIndex++;
        }

	for(int i = 0; i < 5; i++)
        {
                SDL_Rect d;
                d.x = 1300 + (i * TILESIZE) + globalX;
                d.y = 400;
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = r2;
                index++;
                destIndex++;
        }

	for(int i = 0; i < 5; i++)
        {
                SDL_Rect d;
                d.x = 1800 + (i * TILESIZE) + globalX;
                d.y = 550;
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = r2;
                index++;
                destIndex++;
        }

	for(int i = 0; i < 1; i++)
        {
                SDL_Rect d;
                d.x = 2200 + (i * TILESIZE) + globalX;
                d.y = 400;
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = r2;
                index++;
                destIndex++;
        }

	for(int i = 0; i < 10; i++)
        {
                SDL_Rect d;
                d.x = 2500 + (i * TILESIZE) + globalX;
                d.y = 200;
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = r2;
                index++;
                destIndex++;
        }

	for(int i = 0; i < 5; i++)
        {
                SDL_Rect d;
                d.x = 3200 + (i * TILESIZE) + globalX;
                d.y = 500;
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = r2;
                index++;
                destIndex++;
        }

	for(int i = 0; i < 5; i++)
        {
                SDL_Rect d;
                d.x = 3375 + (i * TILESIZE) + globalX;
                d.y = 500;
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = r2;
                index++;
                destIndex++;
        }

	for(int i = 0; i < 3; i++)
        {
                SDL_Rect d;
                d.x = 3375 + globalX;
                d.y = 500 - (i * TILESIZE);
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = dirt;
		if(i == 2)
		{
			tileStartRects[index] = r2;
		}
                index++;
                destIndex++;
        }

	for(int i = 0; i < destIndex; i++)
	{
		SDL_RenderCopy(renderer, currTile, &tileStartRects[i], &tileDestRects[i]);
	}

	//render in non-collidable sign
	SDL_Rect signStart, signDest;
	signStart.x = 16;
	signStart.y = 16*4;
	signStart.w = 16;
	signStart.h = 16;
        signDest.x = 300 + (16 * 5) + globalX;
        signDest.y = 500 - TILESIZE;
        signDest.w = TILESIZE;
        signDest.h = TILESIZE;
        SDL_RenderCopy(renderer, currTile, &signStart, &signDest);

	return destIndex;
}
