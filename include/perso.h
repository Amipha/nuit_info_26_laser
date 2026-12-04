#ifndef PERSO_H
#define PERSO_H

#include "raylib.h"

// Ordre = ligne dans les spritesheets idle et run
typedef enum {
    DIR_DOWN = 0,
    DIR_RIGHT,
    DIR_UP,
    DIR_LEFT
} Direction;

typedef enum {
    STATE_IDLE = 0,
    STATE_RUN,
    STATE_HURT,     // clignote en rouge et ne prend plus de coup, dure HURT_TIME
    STATE_DEATH     // animation jouée une fois, reste sur la dernière frame
} PlayerState;

// Apparence partagée : chargée une fois, copiée (simples identifiants GPU) dans chaque Player
typedef struct {
    Texture2D idle, run, death;
} Skin;

typedef struct {
    Vector2 position;
    float size;
    float speed;
    int hp;
    Direction dir;              // dernier sens de déplacement : le perso tire par là
    PlayerState state;
    int frame;                  // frame en cours dans l'animation
    float timer;                // temps depuis la dernière frame
    float hurtTimer;            // temps restant en STATE_HURT
    float shootCooldown;        // temps avant le prochain tir
    Texture2D gun;              // pistolet tenu ; id 0 = pas d'arme (les monstres)
    Skin skin;
} Player;

// Apparence : prefix "dossier/Nom" charge Nom_idle.png, Nom_run.png, Nom_death.png
Skin LoadSkin(const char *prefix);
void UnloadSkin(Skin skin);

Player InitPlayer(Vector2 startPos, float size, float speed, int hp, Skin skin);

// Briques réutilisées par les monstres
void AnimatePlayer(Player *player, float dt);
void MovePlayer(Player *player, Vector2 move, float dt, Rectangle arena);

// Joueur au clavier : ZQSD / flèches
void UpdatePlayer(Player *player, float dt, Rectangle arena);
bool PlayerTryShoot(Player *player);        // ESPACE, avec cadence limitée
Vector2 PlayerAim(const Player *player);    // vecteur unitaire du regard
Vector2 PlayerGunTip(const Player *player); // bout du canon (départ des balles)

void HurtPlayer(Player *player);   // -1 pv, clignote ou meurt ; ignoré pendant le clignotement
bool IsPlayerDead(const Player *player);
Rectangle PlayerHitbox(const Player *player);
void DrawPlayer(const Player *player);

#endif
