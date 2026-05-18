#include "player.h"

void InitPlayer(Player *p, int x) {
    ResetPlayer(p, x);
    p->color = LIGHTGRAY;
}

void ResetPlayer(Player *p, int x) {
    p->rect = (Rectangle){ x, ((float)WINDOW_HEIGHT / 2) - ((float)PLAYER_HEIGHT / 2), PLAYER_WIDTH, PLAYER_HEIGHT};
    p->score = 0;
}

void DrawPlayer(const Player *p) {
    DrawRectangleRec(p->rect, p->color);
}

void DrawScores(const Player *p1, const Player *p2) {
    const char *text = TextFormat("%d : %d", p1->score, p2->score);
    int textw = MeasureText(text, 40);

    DrawText(text, WINDOW_WIDTH/2 - (textw / 2), 10, 40, GREEN);
}

void UpdatePlayer(Player *p, int up_key, int down_key) {
    float dt = GetFrameTime();
    if (IsKeyDown(up_key)) {
        p->rect.y -= 250.0f * dt;
    }
    if (IsKeyDown(down_key)) {
        p->rect.y += 250.0f * dt;
    }

    if ((p->rect.y + p->rect.height) > (WINDOW_HEIGHT - 10)) {
        p->rect.y = WINDOW_HEIGHT - p->rect.height - 10;
    }

    if (p->rect.y < 10) {
        p->rect.y = 10;
    }
}
