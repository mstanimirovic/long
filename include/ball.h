#pragma once

#include <math.h>
#include "game.h"
#include "player.h"
#include "raylib.h"

#define BALL_RADIUS 10

typedef struct {
    int x, y;
    int radius;
    int speedX, speedY; // pixels per second
    Color color;
} Ball;

void InitBall(Ball *b);
void ResetBall(Ball *b);
void HandlePaddleCollision(Ball *b, Rectangle pad, bool isLeftPaddle, Sound *s);
void UpdateBall(Ball *b, Player *p1, Player *p2, Sound *hit_sound, Sound *score_sound);
void DrawBall(const Ball *b);
