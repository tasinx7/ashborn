#include "menuManager.hpp"
#include "levelManager.hpp"

#ifndef SPRITE_H
#define SPRITE_H

struct Sprite {
	int x, y, width, height;

	int moveRight[100], rightCount, rightIndex;
	int moveLeft[100], leftCount, leftIndex;
	int jump[100], jumpCount, jumpIndex;
	int attack[100], attackCount, attackIndex;

	bool isAttacking;
	bool holdingAttack;

	int stillImage;
	int standLeft;

	bool lookingRight;

	Sprite(){}

	Sprite(int _x, int _y, int _width, int _height){
		x = _x;
		y = _y;
		width = _width;
		height = _height;

		// Initializing animation index
		rightCount = rightIndex = 0;
		leftCount = leftIndex = 0;
		jumpCount = jumpIndex = 0;
		attackCount = attackIndex = 0;
		stillImage = 0;

		isAttacking = false;
		holdingAttack = false;
		lookingRight = true;
	}
};


Sprite harry = Sprite(0, 25, 452, 339); //Initializing Harry


void heroImageSourcer() {

	harry.stillImage = iLoadImage("assets\\harry_right_walk\\harry_stand_right.png");
	harry.standLeft = iLoadImage("assets\\harry_left_walk\\harry_stand_left.png");

	harry.rightCount = 11;
	harry.moveRight[0] = iLoadImage("assets\\harry_right_walk\\wr1.png");
	harry.moveRight[1] = iLoadImage("assets\\harry_right_walk\\wr2.png");
	harry.moveRight[2] = iLoadImage("assets\\harry_right_walk\\wr3.png");
	harry.moveRight[3] = iLoadImage("assets\\harry_right_walk\\wr4.png");
	harry.moveRight[4] = iLoadImage("assets\\harry_right_walk\\wr5.png");
	harry.moveRight[5] = iLoadImage("assets\\harry_right_walk\\wr6.png");
	harry.moveRight[6] = iLoadImage("assets\\harry_right_walk\\wr7.png");
	harry.moveRight[7] = iLoadImage("assets\\harry_right_walk\\wr8.png");
	harry.moveRight[8] = iLoadImage("assets\\harry_right_walk\\wr9.png");
	harry.moveRight[9] = iLoadImage("assets\\harry_right_walk\\wr10.png");
	harry.moveRight[10] = iLoadImage("assets\\harry_right_walk\\wr11.png");

	harry.leftCount = 11;
	harry.moveLeft[0] = iLoadImage("assets\\harry_left_walk\\wl1.png");
	harry.moveLeft[1] = iLoadImage("assets\\harry_left_walk\\wl2.png");
	harry.moveLeft[2] = iLoadImage("assets\\harry_left_walk\\wl3.png");
	harry.moveLeft[3] = iLoadImage("assets\\harry_left_walk\\wl4.png");
	harry.moveLeft[4] = iLoadImage("assets\\harry_left_walk\\wl5.png");
	harry.moveLeft[5] = iLoadImage("assets\\harry_left_walk\\wl6.png");
	harry.moveLeft[6] = iLoadImage("assets\\harry_left_walk\\wl7.png");
	harry.moveLeft[7] = iLoadImage("assets\\harry_left_walk\\wl8.png");
	harry.moveLeft[8] = iLoadImage("assets\\harry_left_walk\\wl9.png");
	harry.moveLeft[9] = iLoadImage("assets\\harry_left_walk\\wl10.png");
	harry.moveLeft[10] = iLoadImage("assets\\harry_left_walk\\wl11.png");

	harry.jumpCount = 1;
	harry.jump[0] = iLoadImage("assets\\harry_jump\\j1.png");

	harry.attackCount = 8;
	harry.attack[0] = iLoadImage("assets\\harry_attack\\a1.png");
	harry.attack[1] = iLoadImage("assets\\harry_attack\\a2.png");
	harry.attack[2] = iLoadImage("assets\\harry_attack\\a3.png");
	harry.attack[3] = iLoadImage("assets\\harry_attack\\a4.png");
	harry.attack[4] = iLoadImage("assets\\harry_attack\\a5.png");
	harry.attack[5] = iLoadImage("assets\\harry_attack\\a6.png");
	harry.attack[6] = iLoadImage("assets\\harry_attack\\a7.png");
	harry.attack[7] = iLoadImage("assets\\harry_attack\\a8.png");

	//harry.lookingRight = true;
}


void renderHero()
{
	if (currentGameState != (GAMEPLAY)) return;

	if (currentHouseState == GRYFFINDOR)
	{
		if (harry_state == harry_still)
		{
			if (harry.lookingRight)
				iShowImage(harry.x, harry.y, harry.width, harry.height, harry.stillImage);
			else
				iShowImage(harry.x, harry.y, harry.width, harry.height, harry.standLeft);
		}
		else if (harry_state == left)
		{
			iShowImage(harry.x, harry.y, harry.width, harry.height, harry.moveLeft[harry.leftIndex]);
			//harry.lookingRight = false;
		}
		else if (harry_state == right)
		{
			iShowImage(harry.x, harry.y, harry.width, harry.height, harry.moveRight[harry.rightIndex]);
			//harry.lookingRight = true;
		}
		else if (harry_state == up)
		{
			iShowImage(harry.x, harry.y, harry.width, harry.height, harry.jump[harry.jumpIndex]);
		}
		else if (harry_state == down && harry.isAttacking)
		{
			if (harry.attackIndex<7) harry.attackIndex += 1;
			iDelayMS(80);
			if (harry.attackIndex >= 7){ // pic er harry er position thik nai
				harry.attackIndex = 7;
				iShowImage(harry.x + 180, harry.y, harry.width, harry.height, harry.attack[harry.attackIndex]);
				iDelayMS(50);
				
			}
			else 
				iShowImage(harry.x, harry.y, harry.width, harry.height, harry.attack[harry.attackIndex]);
		}
	}
}


void heroMoveRight()
{
	if (currentGameState == GAMEPLAY) {
		harry.rightIndex++;
		if (harry.rightIndex >= harry.rightCount) harry.rightIndex = 0;

		if (harry.x <= SCREEN_WIDTH / 7)
			harry.x += 7;

		harry_state = right;
		harry.lookingRight = true;
	}
}

void heroMoveLeft()
{
	if (currentGameState == GAMEPLAY) {
		harry.leftIndex++;
		if (harry.leftIndex >= harry.leftCount) harry.leftIndex = 0;

		if (harry.x >= SCREEN_WIDTH / 7)
			harry.x -= 7;

		harry_state = left;
		harry.lookingRight = false;
	}
}

// 🔹 Attack frame updater
void updateAttackFrame() {
	if (harry.isAttacking) {
		harry.attackIndex++;
		iDelayMS(80);
		if (harry.attackIndex >= harry.attackCount) {
			if (harry.holdingAttack) {
				harry.attackIndex = harry.attackCount - 1; // stay last frame
			}
			else {
				harry.attackIndex = 0;
				harry.isAttacking = false;
				harry_state = harry_still;
			}
		}
	}
}

#endif // SPRITE_H
