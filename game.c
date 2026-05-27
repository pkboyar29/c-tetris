#include "game.h"
#include "raylib.h"
#include "stdio.h"
#include "stdlib.h"
#include "stdbool.h"
#include "string.h"
#include "math.h"

// NOTE: in bag and grid tetromino type is always defined as type + 1
int shapes[7][4][4] = {
    // TETROMINO_I
    {
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // TETROMINO_O
    {
        {1,1,0,0},
        {1,1,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // TETROMINO_T
    {
        {0,1,0,0},
        {1,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // TETROMINO_S
    {
        {0,1,1,0},
        {1,1,0,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // TETROMINO_Z
    {
        {1,1,0,0},
        {0,1,1,0},
        {0,0,0,0},
        {0,0,0,0}
    },
    // TETROMINO_J
    {
        {0,1,0,0},
        {0,1,0,0},
        {1,1,0,0},
        {0,0,0,0}
    },
    // TETROMINO_L
    {
        {1,0,0,0},
        {1,0,0,0},
        {1,1,0,0},
        {0,0,0,0}
    }
};
Color colors[7] = {
    SKYBLUE,
    YELLOW,
    PURPLE,
    GREEN,
    RED,
    BLUE,
    ORANGE
};

GameState gameState = GAMEPLAY;

int bag[7] = { 0 };
Tetromino activeT;
int tCoords[4][2];

int grid[20][10];

float fallDelay = 0.9f;
float timer = 0;
float elapsedTime = 0; // seconds
int score = 0;
int lines = 0;

GameState GetGameState() {
    return gameState;
}

void FillBag() {
    // fill
    for (int i = 0; i < 7; i++) {
        bag[i] = i + 1;
    }

    // fisher-yates shuffle
    for (int i = 6; i > 0; i--) {
        int j = rand() % (i + 1);

        int temp = bag[i];
        bag[i] = bag[j];
        bag[j] = temp;
    }
}

// TODO: make operation with O(1) space (if it's possible)
void Transpose(int matrix[4][4]) {
    int copiedMatrix[4][4];
    memcpy(copiedMatrix, matrix, 16 * sizeof(int));
    
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            matrix[x][y] = copiedMatrix[y][x];
        }
    }
}

// TODO: make operation with O(1) space (if it's possible)
void ReverseEachRow(int matrix[4][4]) {
    for (int y = 0; y < 4; y++) {
        int l = 0;
        int r = 3;

        while (l < r) {
            int leftVal = matrix[y][l];
            matrix[y][l] = matrix[y][r];
            matrix[y][r] = leftVal;
            
            l++;
            r--;
        }
    }
}

// TODO: make operation with O(1) space (if it's possible)
void ReverseEachColumn(int matrix[4][4]) {
    for (int x = 0; x < 4; x++) {
        int l = 0;
        int r = 3;

        while (l < r) {
            int leftVal = matrix[l][x];
            matrix[l][x] = matrix[r][x];
            matrix[r][x] = leftVal;

            l++;
            r--;
        } 
    }
}

bool IsCollidingWithGrid(int coords[4][2]) {
    for (int i = 0; i < 4; i++) {
        int x = coords[i][0];
        int y = coords[i][1];

        if (grid[y][x] != 0) {
            return true;
        }
    }

    return false;
}

void RotateShape(TetrominoType tetrominoType, int rotation, int rotatedShape[4][4]) {
    int (*shape)[4] = shapes[tetrominoType];
    memcpy(rotatedShape, shape, 16 * sizeof(int));

    if (tetrominoType == TETROMINO_O) {
        return;
    }
    if (rotation == 0) {
        return;
    }
    
    if (rotation == 1) { // +90
        Transpose(rotatedShape);
        ReverseEachRow(rotatedShape);
    } else if (rotation == 2) { // +180
        ReverseEachColumn(rotatedShape);
        ReverseEachRow(rotatedShape);
    } else if (rotation == 3) { // -90
        Transpose(rotatedShape);
        ReverseEachColumn(rotatedShape);
    }
}

void SetTetrominoCoords(Tetromino tetromino, int coords[4][2]) {
    int rotatedShape[4][4];
    RotateShape(tetromino.type, tetromino.rotation, rotatedShape);

    int i = 0;
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (rotatedShape[y][x] == 1) {
                coords[i][0] = tetromino.x + x;
                coords[i][1] = tetromino.y + y;
                i++;
            }
        }
    }
}

void RotateTetromino() {
    int newRotation;
    if (activeT.rotation == 3) {
        newRotation = 0;
    } else {
        newRotation = activeT.rotation + 1;
    }

    int sampleCoords[4][2];
    Tetromino sampleT = {activeT.x, activeT.y, activeT.type, newRotation};
    SetTetrominoCoords(sampleT, sampleCoords);

    for (int i = 0; i < 4; i++) {
        int sampleX = sampleCoords[i][0];
        int sampleY = sampleCoords[i][1];

        if (sampleX < 0) { // through left border
            activeT.x += 1;
        } else if (sampleX > 9) { // through right border
            activeT.x -= 1;
        } else if (grid[sampleY][sampleX] != 0) { // through other tetrominos on grid
            return;
        }
    }

    activeT.rotation = newRotation;
    SetTetrominoCoords(activeT, tCoords);
}

void SpawnTetromino() {
    for (int i = 0; i < 7; i++) {
        if (bag[i] != 0) {
            // TODO: start x position could be 3, 4 for different tetromino types
            activeT = (Tetromino){3, 0, (TetrominoType)bag[i] - 1, 0};
            bag[i] = 0;

            if (i == 6) { // filling bag if it became empty
                FillBag();
            }

            break;
        }
    }

    SetTetrominoCoords(activeT, tCoords);

    if (IsCollidingWithGrid(tCoords)) {
        gameState = GAME_OVER;
    }
}

void PauseGame() {
    if (gameState == GAME_OVER) {
        return;
    }

    if (gameState == GAMEPLAY) {
        gameState = PAUSE_MENU;
    } else {
        gameState = GAMEPLAY;
    }
}

void StartNewGame() {
    gameState = GAMEPLAY;

    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 10; x++) {
            grid[y][x] = 0;
        }
    }

    score = 0;
    lines = 0;
    elapsedTime = 0;

    FillBag();
    SpawnTetromino();
}

void InitGame(int fieldLength, int *gridWidth, int *gridHeight) {    
    *gridWidth = fieldLength * 10; // 300
    *gridHeight = fieldLength * 20; // 600

    StartNewGame();
}

void DrawTetromino(int tCoords[4][2], TetrominoType type, int startX, int startY, int fieldLength) {
    Color color = colors[type];

    for (int i = 0; i < 4; i++) {
        int x = startX + tCoords[i][0] * fieldLength;
        int y = startY + tCoords[i][1] * fieldLength;

        DrawRectangle(x, y, fieldLength, fieldLength, color);
        DrawRectangleLines(x, y, fieldLength, fieldLength, LIGHTGRAY);
    }
};

void DrawActiveTetromino(int fieldLength) {
    DrawTetromino(tCoords, activeT.type, 0, 0, fieldLength);
};

void DrawNextTetromino(int startX, int startY, int fieldLength) {
    for (int i = 0; i < 7; i++) {
        if (bag[i] != 0) {
            TetrominoType type = bag[i] - 1;
            int nextTCoords[4][2];
            SetTetrominoCoords((Tetromino){0, 0, type, 0}, nextTCoords);

            DrawTetromino(nextTCoords, type, startX, startY, fieldLength);
            break;
        }
    }
}

void DrawTetrisGrid(int fieldLength) {    
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 10; x++) {
            if (grid[y][x] != 0) {
                Color color = colors[grid[y][x] - 1];
                
                DrawRectangle(x * fieldLength, y * fieldLength, fieldLength, fieldLength, color);
                DrawRectangleLines(x * fieldLength, y * fieldLength, fieldLength, fieldLength, LIGHTGRAY);
            }
        }
    }
}

void DrawGhostPiece(int fieldLength) {
    int counter = 1;
    while (true) {
        bool shouldStop = false;

        for (int i = 0; i < 4; i++) {
            int x = tCoords[i][0];
            int y = tCoords[i][1] + counter;

            if (y >= 19 || grid[y + 1][x] != 0) {
                shouldStop = true;
            }
        }
        if (shouldStop) {
            break;
        }

        counter++;
    }

    if (counter <= 3) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        int x = tCoords[i][0] * fieldLength;
        int y = (tCoords[i][1] + counter) * fieldLength;

        DrawRectangle(x, y, fieldLength, fieldLength, GRAY);
    }
}

void LockTetromino() {
    int type = activeT.type + 1;
    for (int i = 0; i < 4; i++) {
        // TODO: maybe extra check if x/y is valid? If it's somehow not valid, we'll go outside grid array
        int x = tCoords[i][0];
        int y = tCoords[i][1];
        
        grid[y][x] = type;
    }
}

void ClearLine(int rowIndex) {
    score += 100;
    lines += 1;

    for (int i = rowIndex; i > 0; i--) {
        bool empty = true;

        for (int j = 0; j < 10; j++) {
            int upperField = grid[i - 1][j];
            if (upperField != 0) {
                empty = false;
            }

            grid[i][j] = upperField;
        }

        if (empty) {
            break;
        }
    }
}


void ClearLines() {
    for (int i = 20 - 1; i >= 0; i--) {
        bool completed = true;
        bool empty = true;
        
        for (int j = 0; j < 10; j++) {
            if (grid[i][j] == 0) {
                completed = false;
            } else {
                empty = false;
            }
        }

        if (empty) {
            break;
        }

        if (completed) {
            ClearLine(i);
            i += 1;
        }
    }
}

bool CanMoveLeft() {
    for (int i = 0; i < 4; i++) {
        int x = tCoords[i][0];
        int y = tCoords[i][1];

        if (x - 1 < 0) {
            return false;
        }

        if (grid[y][x - 1] != 0) {
            return false;
        }
    }

    return true;
}

bool CanMoveRight() {
    for (int i = 0; i < 4; i++) {
        int x = tCoords[i][0];
        int y = tCoords[i][1];

        if (x + 1 > 9) {
            return false;
        }

        if (grid[y][x + 1] != 0) {
            return false;
        }
    }

    return true;
}

bool CanMoveDown() {
    for (int i = 0; i < 4; i++) {
        int x = tCoords[i][0];
        int y = tCoords[i][1];

        // tetromino is on lowest row
        if (y == 19) {
            return false;
        }

        // tetromino is above some another tetromino
        if (grid[y + 1][x] != 0) {
            return false;
        }
    }

    return true;
}

void TryMoveDown(bool updateScore) {
    if (updateScore) {
        score += 1;
    }

    if (CanMoveDown()) {
        activeT.y += 1;
        SetTetrominoCoords(activeT, tCoords);
    } else {
        LockTetromino();
        ClearLines();

        SpawnTetromino();
    }
}

void UpdateTetrominoFall() {
    timer += GetFrameTime(); // adding delta time
    elapsedTime += GetFrameTime();
    
    if (timer >= fallDelay) {
        timer = 0;

        TryMoveDown(false);
    }
};

void TryMoveLeft() {
    if (CanMoveLeft()) {
        activeT.x -= 1;
        SetTetrominoCoords(activeT, tCoords);
    }
}

void TryMoveRight() {
    if (CanMoveRight()) {
        activeT.x += 1;
        SetTetrominoCoords(activeT, tCoords);
    }
}

int GetScore() {
    return score;
}

int GetLines() {
    return lines;
}

void GetElapsedTimeString(char str[], int size) {
    int roundedTime = (int) round(elapsedTime);
    int minutes = roundedTime / 60;
    int seconds = roundedTime % 60;

    snprintf(str, size, "%02d:%02d", minutes, seconds);
}