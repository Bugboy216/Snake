// CMakeRaylibForLinux.cpp : Defines the entry point for the application.
//

#include "CMakeRaylibForLinux.h"
#include "include/raylib.h"
#include <string>
#include <cmath>

using namespace std;


int main()
{

	// ? START VARIABLES
	Rectangle snake[5];
	Rectangle rec = { 0, 0, 20, 20 };
	bool isMovingForward = false;
	bool isMovingBackward = false;
	bool isMovingRight = false;
	bool isMovingLeft = false;
	int moveSpeed = 0;
	bool isGameStarted = false;
	bool lastAppleEaten = true;
	Rectangle apple;
	//? END VARIABLES

	//! INITALIZE CORE GAME STUFF N SHIT
	Rectangle head = {100.0f, 100.0f, 20.0f, 20.0f};
	snake[0] = head;
	for (int i = 0; i<1; i++) {
		snake[i + 1] = {100.0f, 100.0f + (i + 1) * 20.0f, 20.0f, 20.0f};
	}
	//! END

	InitWindow(620, 580, "WINDOW");
	SetTargetFPS(5);

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(BLACK);
		//DrawRectangleRec(rec, RED);
		int snakeSize = sizeof(snake) / sizeof(snake[0]);
		for (int i = 0; i < snakeSize; i++) {
			DrawRectangleRec(snake[i], RED);
		}
		//ClearBackground(LIGHTGRAY);
		if (!isGameStarted) {
			DrawText("PRESS SPACE TO START", 0, 300, 48, GREEN);
			if (!isGameStarted && IsKeyPressed(KEY_SPACE)) {
    			isGameStarted = true;
				moveSpeed = 20;
			}
		}
		else {

		if (lastAppleEaten) {
			double time = GetTime();
			apple = { 
    		(float)GetRandomValue(0, 620 - 20), 
    		(float)GetRandomValue(0, 580 - 20), 
    		20, 20 
			};
			DrawRectangleRec(apple, GREEN);
			lastAppleEaten = false;
		}

		if (CheckCollisionRecs(apple, snake[0])) {
			std::cout << "apple eaten" << "\n";
		}


		if (IsKeyDown(KEY_D) && isMovingRight != true) {
			isMovingForward = false;
			isMovingBackward = false;
			isMovingRight = true;
		}
		if (IsKeyDown(KEY_A) && isMovingRight != true) {
			isMovingForward = false;
			isMovingBackward = false;
			isMovingLeft = true;
		}
		if (IsKeyDown(KEY_W) && isMovingBackward != true) {
			isMovingForward = true;
			isMovingLeft = false;
			isMovingRight = false;
		}
		if (IsKeyDown(KEY_S) && isMovingForward != true) {
			isMovingBackward = true;
			isMovingLeft = false;
			isMovingRight = false;
		}
		
		for (int i = snakeSize - 1; i > 0; i--) {
			//std::cout << snakeSize << "\n";
    		snake[i] = snake[i - 1];  // each segment takes the position of the one before it
		}


		if (isMovingForward == true) snake[0].y -= moveSpeed;
		if (isMovingBackward == true) snake[0].y += moveSpeed;
		if (isMovingRight == true) snake[0].x += moveSpeed;
		if (isMovingLeft == true) snake[0].x -= moveSpeed;

	}
		EndDrawing();
	}


	CloseWindow();
	return 0;
}
