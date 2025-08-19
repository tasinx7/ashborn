#include "iGraphics.h"
#include "declarations.hpp"
#include "menuManager.hpp"
#include "levelManager.hpp"
#include "sounds.hpp"
#include "sprite.hpp"


void iDraw()
{
	iClear();
	
	gamestateChanger();

	menuButtonHover();
	
	houseFlagHover();
	
	levelHover();
	
	renderLevel();
	renderHero();

}
	


void iMouseMove(int mx, int my){}


void iPassiveMouseMove(int mx, int my)
{
	hoverButtonPosition(mx, my);
	
	hoverHouseFlagPosition(mx, my);
	
	hoverLevelPosition(mx, my);
}


void iMouse(int button, int state, int mx, int my)
{
	
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
	{
		
		//printf("x = %d\ny = %d\n", mx, my);

		if (currentGameState == MENU)
			menuButtonClicker(mx, my);
		
		else if (currentGameState == HOUSE_SELECTION)
			houseFlagClicker(mx, my);
		
		else if (currentGameState == LEVEL_SELECTION)
			levelClicker(mx, my);
		
	}
	
	
	if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
	{
		
	}
}

// Special Keys:
// GLUT_KEY_F1, GLUT_KEY_F2, GLUT_KEY_F3, GLUT_KEY_F4, GLUT_KEY_F5, GLUT_KEY_F6, GLUT_KEY_F7, GLUT_KEY_F8, GLUT_KEY_F9, GLUT_KEY_F10, GLUT_KEY_F11, GLUT_KEY_F12, 
// GLUT_KEY_LEFT, GLUT_KEY_UP, GLUT_KEY_RIGHT, GLUT_KEY_DOWN, GLUT_KEY_PAGE UP, GLUT_KEY_PAGE DOWN, GLUT_KEY_HOME, GLUT_KEY_END, GLUT_KEY_INSERT

void fixedUpdate()
{
	if (isKeyPressed('w') || isSpecialKeyPressed(GLUT_KEY_UP))
	{
		
		/*if (currentGameState == GAMEPLAY){
			jumping = 1;
			harryY += jumpdistance;

			glutPostRedisplay();

			glutTimerFunc(100, [](int value){
				harryY = baseY;
				jumping = 0;
				glutPostRedisplay();
			}, 0);

			harry_state = up;


		}*/
	}

	if (isKeyPressed('a') || isSpecialKeyPressed(GLUT_KEY_LEFT))
	{
		heroMoveLeft();
		updateLevelScroll();

	}


	if (isKeyPressed('d') || isSpecialKeyPressed(GLUT_KEY_RIGHT))
	{
		heroMoveRight();
		updateLevelScroll();

	}

	// 🔹 Attack handling
	if (isKeyPressed('f')) {
		if (currentGameState == GAMEPLAY && !harry.isAttacking) {
			harry.holdingAttack = true;
			if (!harry.isAttacking) {
				harry.isAttacking = true;
				harry.attackIndex = 0;
				harry_state = down;
			}
		}
	}
	else if (harry.isAttacking && harry.attackIndex>=7){
		iDelay(1);
		harry.isAttacking = false;
		harry.attackIndex = 0;
		harry_state = harry_still;
	}
}


int main()
{
		
	iInitialize(SCREEN_WIDTH, SCREEN_HEIGHT, "Ashborn: Echoes of Defiance");

	menuImageSourcer();
	heroImageSourcer();
	//menuMusic();
	loadLevelImages();

	// 🔹 Timer to control attack frame animation speed
	//iSetTimer(05, updateAttackFrame); // 100ms per frame

	iStart();
	return 0;

}