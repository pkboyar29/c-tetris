#include "raylib.h"
#include "stdio.h"
#include "game.h"
#include "time.h"
#include "stdlib.h"

#define FIELD_LENGTH 30

int main(void) {
    srand(time(NULL));

    int gridWidth;
    int gridHeight;
    InitGame(FIELD_LENGTH, &gridWidth, &gridHeight);

    int windowWidth = gridWidth + 250;
    int windowHeight = gridHeight;
    InitWindow(windowWidth, windowHeight, "raylib - screen window");

    // TODO: on the left, right and top there's no line
    RenderTexture2D gridTarget = LoadRenderTexture(gridWidth, gridHeight);
    BeginTextureMode(gridTarget);
    ClearBackground(BLACK);
    // int counter = 0;
    for (int x = 1; x < gridWidth; x += FIELD_LENGTH) {
        DrawLine(x, 0, x, gridHeight, LIGHTGRAY);
        // counter++; // 10
    }

    for (int y = 0; y < gridHeight; y += FIELD_LENGTH) {
        DrawLine(0, y, gridWidth, y, LIGHTGRAY);
    }
    // printf("%d\n", counter);
    EndTextureMode();

    char elapsedTimeStr[] = "00:00";

    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        DrawTexture(gridTarget.texture, 0, 0, LIGHTGRAY);

        DrawActiveTetromino(FIELD_LENGTH);
        DrawGhostPiece(FIELD_LENGTH);
        DrawTetrisGrid(FIELD_LENGTH);

        GetElapsedTimeString(elapsedTimeStr, sizeof(elapsedTimeStr));
        DrawText(elapsedTimeStr, 350, 20, 20, GRAY);
        DrawText("next", 350, 50, 20, WHITE);
        DrawNextTetromino(350, 75, FIELD_LENGTH);

        DrawText(TextFormat("score: %i", GetScore()), 350, 200, 20, RED);
        DrawText(TextFormat("lines: %i", GetLines()), 350, 230, 20, RED);

        if (GetGameState() == GAME_OVER) {
            DrawRectangle(0, 0, gridWidth, gridHeight, Fade(BLACK, 0.7f));

            // TODO: i can define and calculate these values in one place
            const char* text = "GAME OVER";
            int fontSize = 30;
            int textWidth = MeasureText(text, fontSize);
            DrawText(text, gridWidth / 2 - textWidth / 2, 100, fontSize, RED);
            
            // TODO: i can define and calculate these values in one place
            int btnWidth = 120;
            int btnHeight = 40;
            int btnX = (gridWidth / 2) - (btnWidth / 2);
            int btnY = 150;
            Rectangle btn = {btnX, btnY, btnWidth, btnHeight};
            DrawRectangleRec(btn, GREEN);

            const char* btnText = "New game";
            int btnFontSize = 20;
            int btnTextWidth = MeasureText(btnText, btnFontSize);
            int btnTextX = btnX + (btnWidth / 2 - btnTextWidth / 2);
            int btnTextY = btnY + (btnHeight / 2) - (btnFontSize / 2);
            DrawText(btnText, btnTextX, btnTextY, btnFontSize, WHITE);

            Vector2 mousePoint = GetMousePosition();
            if (CheckCollisionPointRec(mousePoint, btn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                StartNewGame();
            }
        }
        else if (GetGameState() == PAUSE_MENU) {
            DrawRectangle(0, 0, gridWidth, gridHeight, Fade(BLACK, 0.7f));

            // TODO: i can define and calculate these values in one place
            const char* text = "PAUSED";
            int fontSize = 30;
            int textWidth = MeasureText(text, fontSize);
            DrawText(text, gridWidth / 2 - textWidth / 2, 100, fontSize, GREEN);

            // TODO: i can define and calculate these values in one place
            int btnWidth = 120;
            int btnHeight = 40;
            int btnX = (gridWidth / 2) - (btnWidth / 2);
            int btnY = 150;
            Rectangle btn = {btnX, btnY, btnWidth, btnHeight};
            DrawRectangleRec(btn, GREEN);

            const char* btnText = "Continue";
            int btnFontSize = 20;
            int btnTextWidth = MeasureText(btnText, btnFontSize);
            int btnTextX = btnX + (btnWidth / 2 - btnTextWidth / 2);
            int btnTextY = btnY + (btnHeight / 2) - (btnFontSize / 2);
            DrawText(btnText, btnTextX, btnTextY, btnFontSize, WHITE);

            Vector2 mousePoint = GetMousePosition();
            if (CheckCollisionPointRec(mousePoint, btn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                PauseGame();
            }
        } else {
            UpdateTetrominoFall();

            // TODO: maybe additionally try to use IsKeyPressedRepeated
            if (IsKeyPressed(KEY_LEFT)) {
                TryMoveLeft();
            } else if (IsKeyPressed(KEY_RIGHT)) {
                TryMoveRight();
            }

            // TODO: i think that I can use IsKeyDown for rotation
            if (IsKeyPressed(KEY_UP)) {
                RotateTetromino();
            }

            if (IsKeyPressed(KEY_DOWN)) {
                TryMoveDown(true);
            }
        }

        if (IsKeyPressed(KEY_SPACE)) {
            PauseGame();
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}