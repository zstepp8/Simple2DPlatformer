#include <SDL.h>
#include "SDL_image.h"
#include <stdio.h>
#include <time.h>
#include <SDL2/SDL_ttf.h>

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

#define NUMPLATFORMS 1000

void loadTiles(SDL_Rect[NUMBLOCKS]);
int displayMainScreen(SDL_Rect tileStartRects[NUMBLOCKS], SDL_Renderer *r, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY, SDL_Rect tileDestRects[NUMBLOCKS]);
int loadLevelOne(SDL_Rect tileStartRects[NUMBLOCKS], SDL_Renderer *r, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY, SDL_Rect tileDestRects[NUMBLOCKS], int *ls, int *xs, int *ys);
void checkPlayerCollision(SDL_Rect &playerHitbox, SDL_Rect blockHitbox, int &left, int &right, int &down, int &up);
void makePlatform(SDL_Rect BlockType, int length, int x, int y, SDL_Rect *tileDestRects, SDL_Rect *tileStartRects, int &index, int &destIndex, int globalX);
void makeVerticalPlatform(SDL_Rect BlockType, int length, int x, int y, SDL_Rect *tileDestRects, SDL_Rect *tileStartRects, int &index, int &destIndex, int globalX);

int main(int argc, char *argv[])
{
	srand(time(NULL));
	int FPS = 60; // did some frames per second math in my SDL_DELAY
	int aPressed = 0, dPressed = 0;
	int currAnimationFrame = 0;
	int canMoveUp = 0, canMoveDown = 0, canMoveRight = 0, canMoveLeft = 0; // define some booleans
	
	int ls[NUMPLATFORMS];
	int ys[NUMPLATFORMS];
	int xs[NUMPLATFORMS];
	int currX = 600;
	for(int i = 0; i < NUMPLATFORMS; i++)
	{
		ls[i] = rand() % 10 + 1;
		if(i == 0)
		{
			ys[i] = 500;
		}
		else
		{
			int z = ((rand() % 5 + 1) * 25);
			
			int r = rand() % 2;
			if(r == 1)
			{
				ys[i] = ys[i-1] + z;
			}
			else
			{
				ys[i] = ys[i-1] - z;
			}
			
			if(ys[i] >= 600)
			{
				ys[i] = ys[i-1] - z;
			}
			else if(ys[i] <= 100)
			{
				ys[i] = ys[i-1] + z;
			}
		}
		if(i == 0)
		{
			currX = 600;
		}
		else
		{
			currX += (rand() % 12 + ls[i-1] + 2) * 25;
		}
		xs[i] = currX;
	}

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
	if(TTF_Init() < 0)
        {
                printf("Error initializing ttf");
                exit(-1);
        }
	
	//Creates the window and renderer
	SDL_CreateWindowAndRenderer(WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN, &w, &r);
	SDL_SetRenderDrawColor(r, 135, 206, 235, 255);
	//Creates source and destination rectangles for my image
	SDL_Rect srcrect;
	srcrect.x = 0; srcrect.y = 0; srcrect.h = CHAR_HEIGHT; srcrect.w = CHAR_WIDTH;
	SDL_Rect charHitbox;
	charHitbox.x = 375; charHitbox.y = (WINDOW_HEIGHT) - (TILESIZE * (GROUNDLAYERS+1)) - (CHAR_HEIGHT); charHitbox.h = CHAR_HEIGHT; charHitbox.w = CHAR_WIDTH;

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

	SDL_Rect tileStartRects[100000];
	loadTiles(tileStartRects);

	SDL_Rect tileDestRects[100000];

	SDL_Surface *currSurface;
        SDL_Texture *currTile;
        currSurface = IMG_Load("Grassy-World-TileSet.png");
	currTile = SDL_CreateTextureFromSurface(r, currSurface);
	
	//background image
	SDL_Surface *bgSurface;
	SDL_Texture *bg;
	bgSurface = IMG_Load("mount.png");
	bg = SDL_CreateTextureFromSurface(r, bgSurface);
	
	//gravity arrow and explainer
	SDL_Surface *arrowSurface;
	SDL_Texture *arrow;
	arrowSurface = IMG_Load("arrow.png");
	arrow = SDL_CreateTextureFromSurface(r, arrowSurface);
	SDL_Rect arrowSrcRect;
	arrowSrcRect.x = 0;
	arrowSrcRect.y = 0;
	arrowSrcRect.w = 100;
	arrowSrcRect.h = 100;
	SDL_Rect arrowDestRect;
	arrowDestRect.x = 715;
	arrowDestRect.y = 30;
	arrowDestRect.w = 30;
	arrowDestRect.h = 30;
	int arrowAngle = 180;
	SDL_Surface *arrowMessageSurface;
	SDL_Texture *arrowMessage;
	arrowMessageSurface = IMG_Load("gravityMessage.png");
	arrowMessage = SDL_CreateTextureFromSurface(r, arrowMessageSurface);
	SDL_Rect arrowMessageSrcRect;
	arrowMessageSrcRect.x = 0;
	arrowMessageSrcRect.y = 0;
	arrowMessageSrcRect.w = 300;
	arrowMessageSrcRect.h = 100;
	SDL_Rect arrowMessageDestRect;
	arrowMessageDestRect.x = 650;
	arrowMessageDestRect.y = 5;
	arrowMessageDestRect.w = 150;
	arrowMessageDestRect.h = 50;



	//text stuff
	TTF_Font *font = TTF_OpenFont("sans.ttf", 24);
        SDL_Color white = {255,255,255};
        SDL_Rect scoreBox;
        scoreBox.x = 350;
        scoreBox.y = 35;
        scoreBox.w = 100;
        scoreBox.h = 50;
        SDL_Rect scoreWordBox;
        scoreWordBox.x = 337;
        scoreWordBox.y = 0;
        scoreWordBox.w = 100;
        scoreWordBox.h = 50;

	while(1)
	{
		SDL_RenderPresent(r); //show everything from the last iteration
		SDL_Delay(1000/FPS); // Delay with FPS math
		SDL_RenderClear(r);
		SDL_RenderCopy(r, bg, NULL, NULL);
		SDL_RenderCopyEx(r, t, &CharacterAnimations[currAnimationFrame], &charHitbox, charAngle, NULL, flip);
		SDL_RenderCopyEx(r, arrow, &arrowSrcRect, &arrowDestRect, arrowAngle, NULL, SDL_FLIP_NONE);
		SDL_RenderCopy(r, arrowMessage, &arrowMessageSrcRect, &arrowMessageDestRect);
//		SDL_RenderCopyEx(
		numBlocksDrawn = loadLevelOne(tileStartRects, r, currTile, TOPGROUNDTILE, FILLERGROUNDTILE, globalX, globalY, tileDestRects, ls, xs, ys);
		
		//display score
		char score[500];
		char scoreWord[500];
		sprintf(score, "%d\n", (int)-globalX);
		sprintf(scoreWord, "Score");
		SDL_Surface *textSurface = TTF_RenderText_Solid(font, score, white);
		SDL_Texture *textTexture = SDL_CreateTextureFromSurface(r, textSurface);
		SDL_RenderCopy(r, textTexture, NULL, &scoreBox);
		SDL_Surface *scoreWordSurface = TTF_RenderText_Solid(font, scoreWord, white);
		SDL_Texture *scoreWordTexture = SDL_CreateTextureFromSurface(r, scoreWordSurface);
		SDL_RenderCopy(r, scoreWordTexture, NULL, &scoreWordBox);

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
						arrowAngle = 180;
					}
					else
					{
						gravity = GRAVITY / 2;
						arrowAngle = 0;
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
			charYAccel = gravity;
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
	//		playerHitbox.x = blockHitbox.x - playerHitbox.w;

		}
	}
	//cant move left
	if(playerHitbox.x >= blockHitbox.x && playerHitbox.x <= blockHitbox.x + blockHitbox.w) 
        {
                if((blockHitbox.y > playerHitbox.y && blockHitbox.y < playerHitbox.y + playerHitbox.h) || (blockHitbox.y + blockHitbox.h < playerHitbox.y + playerHitbox.h && blockHitbox.y + blockHitbox.h > playerHitbox.y))
                {
                        //collision detected
                        left = 0;
	//		playerHitbox.x = blockHitbox.x + blockHitbox.w;
                }
        }
	//cant move down
	if(playerHitbox.y + playerHitbox.h >= blockHitbox.y && playerHitbox.y + playerHitbox.h <= blockHitbox.y + 10)
	{
		if((blockHitbox.x >= playerHitbox.x && blockHitbox.x <= playerHitbox.x + playerHitbox.w) || (blockHitbox.x + blockHitbox.w >= playerHitbox.x && blockHitbox.x + blockHitbox.w <= playerHitbox.x + playerHitbox.w))
		{
			if(blockHitbox.x == playerHitbox.x + playerHitbox.w)
			{}
			else
			{
				//collision detected
				down = 0;
				playerHitbox.y = blockHitbox.y - playerHitbox.h;
			}
		}
	}

	//cant move up
        if(playerHitbox.y <= blockHitbox.y + blockHitbox.h && playerHitbox.y >= blockHitbox.y)
        {
                if((blockHitbox.x > playerHitbox.x && blockHitbox.x < playerHitbox.x + playerHitbox.w) || (blockHitbox.x + blockHitbox.w > playerHitbox.x && blockHitbox.x + blockHitbox.w < playerHitbox.x + playerHitbox.w))
                {
                        //collision detected
                        up = 0;
			playerHitbox.y = blockHitbox.y + blockHitbox.h + 1;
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
	SDL_Rect grassyCenter;
	grassyCenter.x = 0;
	grassyCenter.y = 0;
	grassyCenter.w = 128/8;
	grassyCenter.h = 128/8;
	tileArray[64] = grassyCenter;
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

int loadLevelOne(SDL_Rect tileStartRects[NUMBLOCKS], SDL_Renderer *renderer, SDL_Texture *currTile, int tile1, int tile2, int globalX, int globalY, SDL_Rect tileDestRects[NUMBLOCKS], int *ls, int *xs, int *ys)
{
	int index = 0, destIndex = 0;


	//render in first platform of blocks
	SDL_Rect grassyLeft; // GRASSY BLOCK LEFT
	grassyLeft.x = 0;
	grassyLeft.y = 0;
	grassyLeft.w = 16;
	grassyLeft.h = 16;
	//tileStartRects[index] = r;
	//index++;

	SDL_Rect grassyCenter; // GRASSY BLOCK CENTER
        grassyCenter.x = 16;
        grassyCenter.y = 0;
        grassyCenter.w = 16;
        grassyCenter.h = 16;

	SDL_Rect dirt; // DIRT BLOCK
       	dirt.x = 16;
        dirt.y = 16;
        dirt.w = 16;
        dirt.h = 16;

	//block type, length, x, y, tileDestRects, tileStartRects, index, destIndex, globalX 
	makePlatform(grassyCenter, 10, 300, 500, tileDestRects, tileStartRects, index, destIndex, globalX);
	/*makePlatform(grassyCenter, 5, 800, 300, tileDestRects, tileStartRects, index, destIndex, globalX);
	makePlatform(grassyCenter, 2, 1000, 150, tileDestRects, tileStartRects, index, destIndex, globalX);
	makePlatform(grassyCenter, 5, 1300, 400, tileDestRects, tileStartRects, index, destIndex, globalX);
	makePlatform(grassyCenter, 5, 1800, 550, tileDestRects, tileStartRects, index, destIndex, globalX);
	makePlatform(grassyCenter, 1, 2200, 400, tileDestRects, tileStartRects, index, destIndex, globalX);
	makePlatform(grassyCenter, 10, 2500, 200, tileDestRects, tileStartRects, index, destIndex, globalX);
	makePlatform(grassyCenter, 5, 3200, 500, tileDestRects, tileStartRects, index, destIndex, globalX);
	makePlatform(grassyCenter, 5, 3375, 500, tileDestRects, tileStartRects, index, destIndex, globalX);
	makeVerticalPlatform(dirt, 4, 3375, 425, tileDestRects, tileStartRects, index, destIndex, globalX);
	makeVerticalPlatform(grassyCenter, 1, 3375, 425, tileDestRects, tileStartRects, index, destIndex, globalX);*/
	
	for(int i = 0; i < NUMPLATFORMS; i++)
	{
	//	printf("%d: %d, %d, %d\n", i, ls[i], xs[i], ys[i]);
		if(ls[i] > 10)
			ls[i] = 10;
		makePlatform(grassyCenter, ls[i], xs[i], ys[i], tileDestRects, tileStartRects, index, destIndex, globalX);
	}
	//printf("through loop\n");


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

void makePlatform(SDL_Rect BlockType, int length, int x, int y, SDL_Rect *tileDestRects, SDL_Rect *tileStartRects, int &index, int &destIndex, int globalX)
{

	for(int i = 0; i < length; i++)
        {

                SDL_Rect d;
                d.x = x + (i * TILESIZE) + globalX;
                d.y = y;
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = BlockType;
                index++;
                destIndex++;
        }
}
void makeVerticalPlatform(SDL_Rect BlockType, int length, int x, int y, SDL_Rect *tileDestRects, SDL_Rect *tileStartRects, int &index, int &destIndex, int globalX)
{
	for(int i = 0; i < length; i++)
        {
        	
                SDL_Rect d;
                d.x = x + globalX;
                d.y = y + (i * TILESIZE);
                d.w = TILESIZE;
                d.h = TILESIZE;
                tileDestRects[destIndex] = d;
                tileStartRects[index] = BlockType;
                index++;
                destIndex++;
        }
}
