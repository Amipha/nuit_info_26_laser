#include "monstres.h"
#include <math.h>

#define MONSTER_SIZE    96.0f
#define MONSTER_SPEED   60.0f   // lent : le joueur va à 200
#define MONSTER_HP      1
#define SPAWN_DELAY     2.5f    // une apparition toutes les SPAWN_DELAY secondes
#define SPAWN_MIN_DIST  250.0f  // n'apparaît pas sur le joueur
#define CORPSE_TIME     1.5f    // reste au sol avant de disparaître

void InitMonsters(Monsters *m)
{
    for (int i = 0; i < MAX_MONSTERS; i++) m->list[i].active = false;
    m->skin = LoadSkin("./ressource/monstres/Monstre");
    m->spawnTimer = SPAWN_DELAY;
}

void UnloadMonsters(Monsters *m)
{
    UnloadSkin(m->skin);
}

static Vector2 Center(const Player *p)
{
    return (Vector2){ p->position.x + p->size / 2, p->position.y + p->size / 2 };
}

static void Spawn(Monsters *m, const Player *target, Rectangle arena)
{
    for (int i = 0; i < MAX_MONSTERS; i++)
    {
        if (m->list[i].active) continue;

        // Position aléatoire dans l'arène, assez loin du joueur (10 essais max)
        Vector2 pos = { 0 };
        Vector2 t = Center(target);
        for (int tries = 0; tries < 10; tries++)
        {
            pos.x = (float)GetRandomValue((int)arena.x, (int)(arena.x + arena.width - MONSTER_SIZE));
            pos.y = (float)GetRandomValue((int)arena.y, (int)(arena.y + arena.height - MONSTER_SIZE));
            float dx = pos.x + MONSTER_SIZE / 2 - t.x, dy = pos.y + MONSTER_SIZE / 2 - t.y;
            if (sqrtf(dx * dx + dy * dy) >= SPAWN_MIN_DIST) break;
        }

        m->list[i].body = InitPlayer(pos, MONSTER_SIZE, MONSTER_SPEED, MONSTER_HP, m->skin);
        m->list[i].active = true;
        m->list[i].deadTime = 0.0f;
        return;
    }
}

void UpdateMonsters(Monsters *m, const Player *target, float dt, Rectangle arena)
{
    m->spawnTimer -= dt;
    if (m->spawnTimer <= 0.0f && !IsPlayerDead(target))
    {
        Spawn(m, target, arena);
        m->spawnTimer = SPAWN_DELAY;
    }

    for (int i = 0; i < MAX_MONSTERS; i++)
    {
        Monster *mo = &m->list[i];
        if (!mo->active) continue;

        AnimatePlayer(&mo->body, dt);

        if (IsPlayerDead(&mo->body))
        {
            mo->deadTime += dt;
            if (mo->deadTime >= CORPSE_TIME) mo->active = false;
            continue;
        }

        // Poursuite : on avance vers le joueur, sauf s'il est mort
        Vector2 move = { 0, 0 };
        if (!IsPlayerDead(target))
        {
            Vector2 a = Center(&mo->body), b = Center(target);
            float dx = b.x - a.x, dy = b.y - a.y;
            float len = sqrtf(dx * dx + dy * dy);
            if (len > 1.0f) move = (Vector2){ dx / len, dy / len };
        }
        MovePlayer(&mo->body, move, dt, arena);
    }
}

bool HitMonster(Monsters *m, Vector2 point)
{
    for (int i = 0; i < MAX_MONSTERS; i++)
    {
        Monster *mo = &m->list[i];
        if (!mo->active || IsPlayerDead(&mo->body)) continue;
        if (CheckCollisionPointRec(point, PlayerHitbox(&mo->body)))
        {
            HurtPlayer(&mo->body);
            return true;
        }
    }
    return false;
}

bool MonsterTouches(const Monsters *m, Rectangle r)
{
    for (int i = 0; i < MAX_MONSTERS; i++)
    {
        const Monster *mo = &m->list[i];
        if (!mo->active || IsPlayerDead(&mo->body)) continue;
        if (CheckCollisionRecs(r, PlayerHitbox(&mo->body))) return true;
    }
    return false;
}

void DrawMonsters(const Monsters *m)
{
    for (int i = 0; i < MAX_MONSTERS; i++)
        if (m->list[i].active) DrawPlayer(&m->list[i].body);
}
