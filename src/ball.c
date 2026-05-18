#include "ball.h"

void InitBall(Ball *b) {
    ResetBall(b);
    b->radius = BALL_RADIUS;
    b->color = BLUE;
}

void DrawBall(const Ball *b) {
    DrawCircle(b->x, b->y, b->radius, b->color);
}

void ResetBall(Ball *b) {
    b->x = WINDOW_WIDTH / 2;
    b->y = WINDOW_HEIGHT / 2;
    float speed = 400.0f;
    b->speedX = (float)GetRandomValue(200, speed);
    if (GetRandomValue(0, 1)) b->speedX = -b->speedX;
    float speedYsq = speed * speed - b->speedX * b->speedX;
    b->speedY = sqrtf(speedYsq);
    if (GetRandomValue(0, 1)) b->speedY = -b->speedY;
}

void HandlePaddleCollision(Ball *b, Rectangle pad, bool isLeftPaddle, Sound *s) {
    // Find the closest point on the paddle rectangle to the ball center
    float closestX = (b->x < pad.x) ? pad.x :
                     (b->x > pad.x + pad.width) ? pad.x + pad.width : b->x;
    float closestY = (b->y < pad.y) ? pad.y :
                     (b->y > pad.y + pad.height) ? pad.y + pad.height : b->y;

    float distX = b->x - closestX;
    float distY = b->y - closestY;
    float distance = sqrtf(distX * distX + distY * distY);

    if (distance < b->radius) {
        // Guard against division by zero when ball center is exactly on the paddle
        if (distance < 0.0001f) return;

        float nx = distX / distance;
        float ny = distY / distance;

        // Only resolve the collision if the ball is actually moving toward the paddle.
        // Without this check, at high FPS the ball can remain inside the collision
        // radius for multiple frames and get deflected back and forth, causing it
        // to accelerate chaotically.
        float approachSpeed = -(b->speedX * nx + b->speedY * ny);
        if (approachSpeed <= 0) return;

        // Push the ball outside the paddle so it no longer overlaps
        float overlap = b->radius - distance;
        b->x += nx * overlap;
        b->y += ny * overlap;

        // Determine bounce angle based on where the ball hit the paddle.
        // relative is in [-1, 1]: -1 = top edge, 0 = center, +1 = bottom edge
        float relative = (b->y - (pad.y + pad.height / 2.0f)) / (pad.height / 2.0f);
        if (relative < -1.0f) relative = -1.0f;
        if (relative >  1.0f) relative =  1.0f;

        // Maximum bounce angle from horizontal (60 degrees)
        float maxAngle = 60.0f * DEG2RAD;
        float angle = relative * maxAngle;

        // Preserve the current total speed
        float speed = sqrtf(b->speedX * b->speedX + b->speedY * b->speedY);

        // Left paddle sends the ball right (+X), right paddle sends it left (-X)
        float dirX = isLeftPaddle ? 1.0f : -1.0f;
        b->speedX = cosf(angle) * speed * dirX;
        b->speedY = sinf(angle) * speed;

        PlaySound(*s);
    }
}

void UpdateBall(Ball *b, Player *p1, Player *p2, Sound *hit_sound, Sound *score_sound) {
    float dt = GetFrameTime();
    b->x += b->speedX * dt;
    b->y += b->speedY * dt;

    // Top border collision — only bounce if the ball is actually moving upward.
    // Without this check, at high FPS the ball can stay inside the border for
    // multiple frames while the sound plays on every single one of them.
    if (b->y - b->radius <= 0 && b->speedY < 0) {
        b->y = b->radius;
        b->speedY = (b->speedY == 0) ? 3 : -b->speedY;
        PlaySound(*hit_sound);
    }

    // Bottom border collision — same guard, only bounce if moving downward
    if (b->y + b->radius >= WINDOW_HEIGHT && b->speedY > 0) {
        b->y = WINDOW_HEIGHT - b->radius;
        b->speedY = (b->speedY == 0) ? 3 : -b->speedY;
        PlaySound(*hit_sound);
    }

    HandlePaddleCollision(b, p1->rect, true,  hit_sound);
    HandlePaddleCollision(b, p2->rect, false, hit_sound);

    // Ball exited left side — player 2 scores
    if (b->x - b->radius <= 0) {
        PlaySound(*score_sound);
        p2->score++;
        ResetBall(b);
    }

    // Ball exited right side — player 1 scores
    if (b->x + b->radius > WINDOW_WIDTH) {
        PlaySound(*score_sound);
        p1->score++;
        ResetBall(b);
    }
}
