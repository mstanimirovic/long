#pragma once

#include "game.h"
#include "raylib.h"

#define PLAYER_WIDTH 20
#define PLAYER_HEIGHT 75

typedef struct {
    Rectangle rect;
    int score;
    Color color;
} Player;

void InitPlayer(Player *p, int x);
void ResetPlayer(Player *p, int x);
void UpdatePlayer(Player *p, int up_key, int down_key);
void DrawPlayer(const Player *p);
void DrawScores(const Player *p1, const Player *p2);
