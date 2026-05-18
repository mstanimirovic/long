#include "ball.h"
#include "game.h"
#include "player.h"
#include "raylib.h"

void ResetGame(Player* p1, Player* p2, Ball* b) {
    ResetPlayer(p1, 10);
    ResetPlayer(p2, WINDOW_WIDTH - 10 - PLAYER_WIDTH);
    ResetBall(b);
}

void DrawMenu() {
    ClearBackground(BLACK);
    DrawText("LONG", WINDOW_WIDTH / 2 - MeasureText("PONG", 60) / 2, 150, 60,
             WHITE);
    DrawText("Press ENTER to Start",
             WINDOW_WIDTH / 2 - MeasureText("Press ENTER to Start", 20) / 2,
             300, 20, GRAY);
}

void DrawWinScreen(int winner) {
    ClearBackground(BLACK);
    const char* msg = (winner == 1) ? "PLAYER 1 WINS!" : "PLAYER 2 WINS!";
    DrawText(msg, WINDOW_WIDTH / 2 - MeasureText(msg, 40) / 2, 200, 40, GOLD);
    DrawText("Press ENTER to Restart",
             WINDOW_WIDTH / 2 - MeasureText("Press ENTER to Restart", 20) / 2,
             300, 20, GRAY);
}

int main(void) {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "LONG");
    InitAudioDevice();
    SetTargetFPS(144);

    Player p1, p2;
    Ball ball;
    Sound hitSound = LoadSound("../assets/hit.wav");
    Sound scoreSound = LoadSound("../assets/score.wav");

    InitPlayer(&p1, 10);
    InitPlayer(&p2, WINDOW_WIDTH - 10 - PLAYER_WIDTH);
    InitBall(&ball);

    GameState state = MENU;
    int winner = 0;
    float timer = 3.0f;

    while (!WindowShouldClose()) {
        switch (state) {
            case MENU:
                if (IsKeyPressed(KEY_ENTER)) {
                    state = COUNTDOWN;
                    ResetGame(&p1, &p2, &ball);
                }
                break;

            case COUNTDOWN:
                timer -= GetFrameTime();
                if (timer <= 0.0f) {
                    state = PLAYING;
                }
                break;

            case PLAYING:
                UpdatePlayer(&p1, KEY_W, KEY_S);
                UpdatePlayer(&p2, KEY_UP, KEY_DOWN);
                UpdateBall(&ball, &p1, &p2, &hitSound, &scoreSound);

                if (p1.score >= 10) {
                    winner = 1;
                    state = WIN;
                } else if (p2.score >= 10) {
                    winner = 2;
                    state = WIN;
                }
                break;

            case WIN:
                if (IsKeyPressed(KEY_ENTER)) {
                    timer = 3.0f;
                    state = COUNTDOWN;
                    ResetGame(&p1, &p2, &ball);
                }
                break;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        switch (state) {
            case MENU:
                DrawMenu();
                break;
            case COUNTDOWN:
                DrawPlayer(&p1);
                DrawPlayer(&p2);

                int displayNumber = (int)(timer + 0.999f);
                const char* numText = TextFormat("%d", displayNumber);
                int textWidth = MeasureText(numText, 80);
                DrawText(numText, WINDOW_WIDTH / 2 - textWidth / 2,
                         WINDOW_HEIGHT / 2 - 40, 80, WHITE);
                break;

            case PLAYING:
                DrawScores(&p1, &p2);
                DrawPlayer(&p1);
                DrawPlayer(&p2);
                DrawBall(&ball);
                break;
            case WIN:
                DrawWinScreen(winner);
                break;
        }

        EndDrawing();
    }

    UnloadSound(hitSound);
    UnloadSound(scoreSound);
    CloseWindow();
    return 0;
}
