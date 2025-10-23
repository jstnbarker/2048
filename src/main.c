#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include "../build/external/raylib-master/src/raylib.h"

//#include "resource_dir.h"	// utility header for SearchAndSetResourceDir

const int screenWidth = 400;
const int screenHeight = 400;
int grid[4][4];

Color colors[12] = {BLUE,   LIME,   RED,   ORANGE,
                    YELLOW, PURPLE, GREEN, SKYBLUE,
                    GOLD,   BROWN,  PINK};
void drawBoard() {
  char temp[5];
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      int val = grid[i][j];
      if (val > 0) {

        sprintf(temp, "%d", (int)pow(2, val));
        DrawRectangle(i * (screenWidth / 4), j * (screenHeight / 4),
                      screenWidth / 4, screenHeight / 4, colors[val]);
        DrawText(temp, i * (screenWidth / 4) + (screenWidth / 4) / 2,
                 j * (screenHeight / 4) + (screenHeight / 4) / 2, 16, BLACK);
      }
    }
  }
}

enum DIRECTION {
	UP,
	DOWN,
	RIGHT,
	LEFT
} d;

const int offsets[4][2] = {
	{-1, 0},
	{ 1, 0},
	{ 0, 1},
	{ 0,-1}
};

struct pos{
	int r, c;
};

bool inBounds(struct pos pos){
	return (pos.c >= 0 && pos.c <= 3 && pos.r >= 0 && pos.r <= 3);
}

struct pos step(struct pos current){
	return (struct pos) {
		current.r+offsets[d][0], 
		current.c+offsets[d][1] 
	};
}

int* at(struct pos pos){
	return &grid[pos.c][pos.r];
}

int isGameOver(){
	int tiles = 0, largest=0;
	for (int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			if(grid[i][j]) tiles++;
			if(grid[i][j]>largest) largest=grid[i][j];
		}
	}
	if (tiles == 16) return 0;
	return largest;
}

void placeNewTile(){
	int x,y;
	do {
		x = GetRandomValue(0,3);
		y = GetRandomValue(0,3);
	} while(grid[x][y] != 0);
	grid[x][y]++;
}

int mergeTile(struct pos start){
	struct pos current = start;
	while(*at(start) != 0){
		if(inBounds(step(current))){
			int nextVal = *at(step(current));
			if (nextVal != 0){
				if(nextVal != *at(start)){
					if (current.r != start.r && current.c != start.c){
						*at(current) = *at(start);
						(*at(start)) = 0;
						break;
					}
				} 
				else {
					(*at(step(current)))++;
					(*at(start))=0;
					break;
				}
				
			}
		} else {
			if(*at(current)==0){
				*at(current) = *at(start);
				*at(start) = 0;
			}
			break;
		}
		current = step(current);
	}
}

void mergeTiles(){
	if (d == UP){
		for(int i = 3; i >= 0; i--){
			for(int j = 3; j >= 0; j--){
				struct pos start = {i,j};
				mergeTile(start);
			}
		}
	}
	else if (d == RIGHT){
		for(int i = 3; i >= 0; i--){
			for(int j = 3; j >= 0; j--){
				struct pos start = {j,i};
				mergeTile(start);
			}
		}
	}
	else if (d == DOWN){
		for(int i = 0; i < 4; i++){
			for(int j = 0; j < 4; j++){
				struct pos start = {i,j};
				mergeTile(start);
			}
		}
	}
	else if (d == LEFT){
		for(int i = 0; i < 4; i++){
			for(int j = 0; j < 4; j++){
				struct pos start = {j,i};
				mergeTile(start);
			}
		}
	}
	return;
}

void reset(){
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			grid[i][j] = 0;
		}
	}
}

void updateBoard(){
	int status = isGameOver();
	if(status == 0) reset();
	if(status == 2048) reset();
	mergeTiles();
	placeNewTile();
}

int main ()
{
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(screenWidth, screenHeight, "twentyfourtyeight");
	int grid[4][4] = {0};

	placeNewTile(grid);
	while (!WindowShouldClose()) {
		if (IsKeyPressed(KEY_UP)) {
			d=UP; 
			updateBoard();
		}
		if (IsKeyPressed(KEY_RIGHT)) {
			d=RIGHT; 
			updateBoard();
		}
		if (IsKeyPressed(KEY_DOWN)) {
			d=DOWN; 
			updateBoard();
		}
		if (IsKeyPressed(KEY_LEFT)) {
			d=LEFT; 
			updateBoard();
		}
		if (IsKeyPressed(KEY_Q)) break;

		BeginDrawing();
		ClearBackground(WHITE);
		drawBoard(grid);
		EndDrawing();
	}
	CloseWindow();
	return 0;
}
