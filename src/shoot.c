#include "shoot.h"

#define BULLET_SPEED  500.0f
#define BULLET_RADIUS 4.0f

void InitBullets(Bullets *b)
{
    for (int i = 0; i < MAX_BULLETS; i++) b->list[i].active = false;
}

void FireBullet(Bullets *b, Vector2 from, Vector2 dir)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (b->list[i].active) continue;          // première place libre
        b->list[i] = (Bullet){ from, { dir.x * BULLET_SPEED, dir.y * BULLET_SPEED }, true };
        return;
    }
}

void UpdateBullets(Bullets *b, float dt, Rectangle arena)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *t = &b->list[i];
        if (!t->active) continue;
        t->pos.x += t->vel.x * dt;
        t->pos.y += t->vel.y * dt;
        if (!CheckCollisionPointRec(t->pos, arena)) t->active = false;
    }
}

void DrawBullets(const Bullets *b)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (!b->list[i].active) continue;
        DrawCircleV(b->list[i].pos, BULLET_RADIUS, ORANGE);
        DrawCircleV(b->list[i].pos, BULLET_RADIUS / 2, YELLOW);
    }
}
