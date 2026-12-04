#ifndef MONSTRES_H
#define MONSTRES_H

#include "perso.h"

#define MAX_MONSTERS 8

// Un monstre EST un Player (même déplacement, animations, blessure, mort),
// sans arme, piloté par une poursuite du joueur au lieu du clavier.
typedef struct {
    Player body;
    bool active;
    float deadTime;     // temps passé au sol avant de disparaître
} Monster;

typedef struct {
    Monster list[MAX_MONSTERS];
    Skin skin;          // sprites du joueur en négatif, partagés
    float spawnTimer;
} Monsters;

void InitMonsters(Monsters *m);
void UnloadMonsters(Monsters *m);
// Apparition aléatoire, loin du joueur, puis marche lente vers lui
void UpdateMonsters(Monsters *m, const Player *target, float dt, Rectangle arena);
// Une balle à cette position touche-t-elle un monstre vivant ? Il est alors blessé.
bool HitMonster(Monsters *m, Vector2 point);
// Un monstre vivant touche-t-il ce rectangle ?
bool MonsterTouches(const Monsters *m, Rectangle r);
void DrawMonsters(const Monsters *m);

#endif // MONSTRES_H
