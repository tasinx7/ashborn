
#ifndef LEVELMANAGER_H
#define LEVELMANAGER_H

#include "sprite.hpp"
#include "declarations.hpp"




struct Level {
	int bgImage;
	int x;          // Current x offset
	int width;
	int height;
};

Level currentLevel;


void loadLevelImages() {
	
	if (currentLevelState == LEVEL1)
	{
		currentLevel.bgImage = iLoadImage("assets\\levelMap\\level1.png");
		currentLevel.x = 0;
		currentLevel.width = 6400;
		currentLevel.height = 720;
	}
}


void renderLevel() 
{
	if (currentGameState != GAMEPLAY) return;

	iShowImage(currentLevel.x, 0, currentLevel.width, currentLevel.height, currentLevel.bgImage);

}


void updateLevelScroll() 
{
	if (currentGameState != GAMEPLAY) return;

	int scrollSpeed = 7;


	// right shift
	if (harry.x > SCREEN_WIDTH / 7 && currentLevel.x > -(currentLevel.width - SCREEN_WIDTH)) {
		
		harry.x = SCREEN_WIDTH / 7;  // Keep hero fixed 
		
		currentLevel.x -= scrollSpeed;
	}

	// left shift
	if (harry.x < SCREEN_WIDTH / 7 && currentLevel.x < 0) {
		
		harry.x = SCREEN_WIDTH / 7;  // Keep hero fixed
		
		currentLevel.x += scrollSpeed;
	}

}


#endif








