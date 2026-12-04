#include "perso.h"
#include <stdio.h>

#define FRAME_SIZE   48      // taille d'une frame des spritesheets (px)
#define FRAME_TIME   0.12f   // durée d'une frame (s)
#define HURT_TIME    0.60f   // durée du clignotement (s)
#define SHOOT_DELAY  0.25f   // temps minimal entre deux tirs (s)
#define GUN_LENGTH   6.0f    // du poing au bout du canon, en pixels de sprite

// Main qui tient le pistolet, en pixels dans une case de 48x48, par direction
static const Vector2 HAND[4] = {
    { 18, 36 },   // bas
    { 26, 37 },   // droite
    { 29, 35 },   // haut
    { 21, 37 },   // gauche
};
// Regard par direction
static const Vector2 AIM[4] = { { 0, 1 }, { 1, 0 }, { 0, -1 }, { -1, 0 } };

Skin LoadSkin(const char *prefix)
{
    char path[256];
    Skin s;
    snprintf(path, sizeof path, "%s_idle.png", prefix);  s.idle  = LoadTexture(path);
    snprintf(path, sizeof path, "%s_run.png", prefix);   s.run   = LoadTexture(path);
    snprintf(path, sizeof path, "%s_death.png", prefix); s.death = LoadTexture(path);
    return s;
}

void UnloadSkin(Skin s)
{
    UnloadTexture(s.idle);
    UnloadTexture(s.run);
    UnloadTexture(s.death);
}

static void SetState(Player *p, PlayerState s)
{
    if (p->state == s) return;
    p->state = s;
    p->frame = 0;
    p->timer = 0.0f;
}

static Texture2D CurrentTexture(const Player *p)
{
    if (p->state == STATE_RUN)   return p->skin.run;
    if (p->state == STATE_DEATH) return p->skin.death;
    return p->skin.idle;
}

Player InitPlayer(Vector2 startPos, float size, float speed, int hp, Skin skin)
{
    Player p = { 0 };
    p.position = startPos;
    p.size = size;
    p.speed = speed;
    p.hp = hp;
    p.dir = DIR_DOWN;
    p.state = STATE_IDLE;
    p.skin = skin;
    return p;
}

void AnimatePlayer(Player *p, float dt)
{
    if (p->shootCooldown > 0.0f) p->shootCooldown -= dt;

    if (p->state == STATE_HURT)
    {
        p->hurtTimer -= dt;
        if (p->hurtTimer <= 0.0f) SetState(p, STATE_IDLE);
    }

    p->timer += dt;
    if (p->timer >= FRAME_TIME)
    {
        p->timer -= FRAME_TIME;
        int count = CurrentTexture(p).width / FRAME_SIZE;
        if (p->state == STATE_DEATH)
        {
            if (p->frame < count - 1) p->frame++;   // s'arrête au sol
        }
        else p->frame = (p->frame + 1) % count;     // boucle
    }
}

void MovePlayer(Player *p, Vector2 move, float dt, Rectangle arena)
{
    if (p->state == STATE_DEATH) return;

    bool moving = move.x != 0.0f || move.y != 0.0f;

    // Le regard suit l'axe dominant du déplacement
    if (moving)
    {
        float ax = move.x < 0 ? -move.x : move.x;
        float ay = move.y < 0 ? -move.y : move.y;
        if (ax > ay) p->dir = move.x < 0 ? DIR_LEFT : DIR_RIGHT;
        else         p->dir = move.y < 0 ? DIR_UP : DIR_DOWN;
    }

    // Pendant le clignotement on bouge, mais on garde l'état HURT
    if (p->state != STATE_HURT) SetState(p, moving ? STATE_RUN : STATE_IDLE);

    // Normalisation diagonale
    if (move.x != 0.0f && move.y != 0.0f)
    {
        move.x *= 0.7071f;
        move.y *= 0.7071f;
    }

    p->position.x += move.x * p->speed * dt;
    p->position.y += move.y * p->speed * dt;

    // Collision : c'est le corps (hitbox) qui bute sur les murs, pas la case entière,
    // sinon le vide autour du héros dans son sprite l'arrête avant le mur
    Rectangle hb = PlayerHitbox(p);
    if (hb.x < arena.x) p->position.x += arena.x - hb.x;
    if (hb.y < arena.y) p->position.y += arena.y - hb.y;
    if (hb.x + hb.width > arena.x + arena.width)   p->position.x -= hb.x + hb.width - (arena.x + arena.width);
    if (hb.y + hb.height > arena.y + arena.height) p->position.y -= hb.y + hb.height - (arena.y + arena.height);
}

void UpdatePlayer(Player *p, float dt, Rectangle arena)
{
    AnimatePlayer(p, dt);

    Vector2 move = { 0.0f, 0.0f };
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    move.y -= 1.0f;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  move.y += 1.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  move.x -= 1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) move.x += 1.0f;

    MovePlayer(p, move, dt, arena);
}

bool PlayerTryShoot(Player *p)
{
    if (p->gun.id == 0 || p->state == STATE_DEATH) return false;
    if (!IsKeyDown(KEY_SPACE) || p->shootCooldown > 0.0f) return false;
    p->shootCooldown = SHOOT_DELAY;
    return true;
}

Vector2 PlayerAim(const Player *p)
{
    return AIM[p->dir];
}

static Vector2 HandPos(const Player *p)
{
    float scale = p->size / FRAME_SIZE;
    return (Vector2){ p->position.x + HAND[p->dir].x * scale,
                      p->position.y + HAND[p->dir].y * scale };
}

Vector2 PlayerGunTip(const Player *p)
{
    float scale = p->size / FRAME_SIZE;
    Vector2 hand = HandPos(p);
    return (Vector2){ hand.x + AIM[p->dir].x * GUN_LENGTH * scale,
                      hand.y + AIM[p->dir].y * GUN_LENGTH * scale };
}

void HurtPlayer(Player *p)
{
    if (p->state == STATE_DEATH || p->state == STATE_HURT) return;
    p->hp--;
    if (p->hp <= 0) {
        SetState(p, STATE_DEATH);
    } else {
        SetState(p, STATE_HURT);
        p->hurtTimer = HURT_TIME;
    }
}

bool IsPlayerDead(const Player *p)
{
    return p->state == STATE_DEATH;
}

// Le héros occupe le tiers central en largeur et les deux tiers bas de sa case
Rectangle PlayerHitbox(const Player *p)
{
    return (Rectangle){ p->position.x + p->size / 3, p->position.y + p->size / 3,
                        p->size / 3, p->size * 2 / 3 };
}

// Pistolet dans la main : crosse sur la main, canon dans le sens du regard
static void DrawGun(const Player *p)
{
    float scale = p->size / FRAME_SIZE;
    Vector2 hand = HandPos(p);
    Vector2 grip = { 2, 3 };                      // poignée dans Pistol.png
    float w = (float)p->gun.width, h = (float)p->gun.height;

    Rectangle src = { 0, 0, w, h };
    Vector2 origin = { grip.x * scale, grip.y * scale };
    float angle = 0.0f;
    switch (p->dir)
    {
        case DIR_RIGHT: break;
        case DIR_LEFT:  src.width = -w; origin.x = (w - grip.x) * scale; break;  // miroir
        case DIR_DOWN:  angle = 90.0f;  break;
        case DIR_UP:    angle = 270.0f; break;
    }
    DrawTexturePro(p->gun, src, (Rectangle){ hand.x, hand.y, w * scale, h * scale }, origin, angle, WHITE);
}

void DrawPlayer(const Player *p)
{
    bool showGun = p->gun.id != 0 && p->state != STATE_DEATH;

    // De dos, le pistolet passe derrière le perso
    if (showGun && p->dir == DIR_UP) DrawGun(p);

    // La mort n'a qu'une ligne ; idle et run ont une ligne par direction
    float row = p->state == STATE_DEATH ? 0 : p->dir * FRAME_SIZE;
    Rectangle source = { p->frame * FRAME_SIZE, row, FRAME_SIZE, FRAME_SIZE };
    Rectangle dest = { p->position.x, p->position.y, p->size, p->size };

    Color tint = WHITE;
    if (p->state == STATE_HURT && ((int)(p->hurtTimer * 20) % 2 == 0)) tint = RED;

    DrawTexturePro(CurrentTexture(p), source, dest, (Vector2){ 0, 0 }, 0.0f, tint);

    if (showGun && p->dir != DIR_UP) DrawGun(p);
}
