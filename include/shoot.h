#ifndef SHOOT_H
#define SHOOT_H

#include "raylib.h"

#define MAX_BULLETS 32

typedef struct {
    Vector2 pos;
    Vector2 vel;
    bool active;
} Bullet;

typedef struct {
    Bullet list[MAX_BULLETS];
} Bullets;

void InitBullets(Bullets *b);
void FireBullet(Bullets *b, Vector2 from, Vector2 dir);    // dir : vecteur unitaire
void UpdateBullets(Bullets *b, float dt, Rectangle arena);  // sort de l'arène = disparaît
void DrawBullets(const Bullets *b);

#endif // SHOOT_H
