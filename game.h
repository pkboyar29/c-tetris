#include "stdbool.h"

#ifndef GAME_H
#define GAME_H

typedef enum {
    TETROMINO_I,
    TETROMINO_O,
    TETROMINO_T,
    TETROMINO_S,
    TETROMINO_Z,
    TETROMINO_J,
    TETROMINO_L
} TetrominoType;

typedef struct {
    int x; // in range from 0 to 9
    int y; // in range from 0 to 19
    TetrominoType type;
    int rotation; // in range from 0 to 3
} Tetromino;

typedef enum {
    GAMEPLAY,
    PAUSE_MENU,
    GAME_OVER
} GameState;

void InitGame(int fieldLength, int *gridWidth, int *gridHeight);
void StartNewGame();
void PauseGame();
GameState GetGameState();
void DrawActiveTetromino(int fieldLength);
void DrawNextTetromino(int startX, int startY, int fieldLength);
void DrawTetrisGrid(int fieldLength);
void DrawGhostPiece(int fieldLength);
void UpdateTetrominoFall();
void TryMoveLeft();
void TryMoveRight();
void TryMoveDown(bool updateScore);
void RotateTetromino();
int GetScore();
int GetLines();
void GetElapsedTimeString(char str[], int size);

#endif