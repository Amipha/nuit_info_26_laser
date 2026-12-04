#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "perso.h"
#include "monstres.h"
#include "shoot.h"

#include <time.h>
#include "room.h"

#include "ui.h"

bool doorActive[DOOR_COUNT] = { false };

// Active ou désactive une porte d'un côté
void SetDoor(DoorSide side, bool active)
{
    if (side >= 0 && side < DOOR_COUNT)
        doorActive[side] = active;
}

// Réinitialise toutes les portes (utile quand on change de pièce)
void ResetDoors(void)
{
    memset(doorActive, 0, sizeof(doorActive));
}

// Synchronise l'affichage des portes avec la salle courante
void SyncDoorsWithNode(const Node *node)
{
    if (!node) return;
    for (int i = 0; i < DOOR_COUNT; i++)
        SetDoor((DoorSide)i, node->doors[i]);
}


// Teintes (multiplient les couleurs de la texture) : sol assombri, murs plus chauds
#define FLOOR_TINT (Color){ 120, 120, 140, 255 }
#define WALL_TINT  (Color){ 255, 190, 150, 255 }

// Répète la texture dans dest au lieu de l'étirer (hauteur de la texture = scale pixels)
static void DrawTiled(Texture2D tex, Rectangle dest, float scale, Color tint)
{
    float k = scale / tex.height;
    Rectangle src = { 0, 0, dest.width / k, dest.height / k };
    DrawTexturePro(tex, src, dest, (Vector2){ 0, 0 }, 0.0f, tint);
}

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Murs + portes par côté");

    Texture2D tile = LoadTexture("./ressource/map/tile.png");
    Texture2D wall = LoadTexture("./ressource/map/wall.png");
    Texture2D door = LoadTexture("./ressource/map/door.png");

    if (tile.id == 0 || wall.id == 0 || door.id == 0)
    {
        printf("ÉCHEC : impossible de charger une texture (./ressource/map/tile.png / ./ressource/map/wall.png / ./ressource/map/door.png)\n");
        if (tile.id) UnloadTexture(tile);
        if (wall.id) UnloadTexture(wall);
        if (door.id) UnloadTexture(door);
        CloseWindow();
        return 1;
    }

    const int tileSize = 64;
    const int wallThickness = 64;

    // Les briques se répètent au lieu d'être étirées
    SetTextureWrap(wall, TEXTURE_WRAP_REPEAT);

    // Portes : proportions de l'image conservées, hauteur = épaisseur du mur,
    // tournées pour que le bas de la porte regarde l'intérieur de la pièce
    const float doorH = (float)wallThickness;
    const float doorW = doorH * door.width / door.height;
    const float half = wallThickness / 2.0f;
    Vector2 doorCenter[DOOR_COUNT] = {
        { screenWidth / 2.0f, half },                   // Haut
        { screenWidth / 2.0f, screenHeight - half },    // Bas
        { half, screenHeight / 2.0f },                  // Gauche
        { screenWidth - half, screenHeight / 2.0f }     // Droite
    };
    float doorAngle[DOOR_COUNT] = { 0.0f, 180.0f, 270.0f, 90.0f };

    SetTargetFPS(60);

    srand((unsigned int)time(NULL));
    Map *dungeon = new_map();
    SyncDoorsWithNode(dungeon->last_node);
    
    
    // Zone où l'on peut marcher : l'écran moins les murs
    Rectangle arena = { wallThickness, wallThickness,
                        screenWidth - 2 * wallThickness, screenHeight - 2 * wallThickness };

    Skin heroSkin = LoadSkin("./ressource/perso/Punk");
    Player p = InitPlayer((Vector2){ screenWidth/2.0f - 48, screenHeight/2.0f - 48 }, 96, 200, 6, heroSkin);
    p.gun = LoadTexture("./ressource/perso/Pistol.png");

    Monsters monsters;
    InitMonsters(&monsters);
    Bullets bullets;
    InitBullets(&bullets);


    GameScreen currentScreen = SCREEN_MENU;
    MenuUI menu = InitMenuUI(screenWidth, screenHeight);
    Texture2D pistolTex = LoadTexture("./ressource/perso/Pistol.png");
    p.gun = pistolTex;


    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        if (currentScreen == SCREEN_MENU)
        {
            if (UpdateMenuUI(&menu))
            {
                // Réinitialise une nouvelle partie complète
                p = InitPlayer((Vector2){ screenWidth/2.0f - 48, screenHeight/2.0f - 48 }, 96, 200, 6, heroSkin);
                p.gun = pistolTex;

                free_map(dungeon);
                dungeon = new_map();
                SyncDoorsWithNode(dungeon->last_node);

                InitMonsters(&monsters);
                InitBullets(&bullets);

                currentScreen = SCREEN_GAME;
            }

            BeginDrawing();
                DrawMenuUI(&menu, screenWidth, screenHeight);
            EndDrawing();
            continue; // Passe directement à la frame suivante
        }

        // --- Le reste de votre code de jeu habituel (UpdatePlayer, collisions, BeginDrawing...) ---

        // Juste après HurtPlayer(&p); : retour immédiat au menu si le joueur meurt
        if (IsPlayerDead(&p))
        {
            currentScreen = SCREEN_MENU;
        }

        UpdatePlayer(&p, dt, arena);

        Rectangle hb = PlayerHitbox(&p);
        DoorSide entered = NONE;

        if (doorActive[DOOR_TOP]    && hb.y <= arena.y + 4.0f                  && fabsf((hb.x + hb.width/2) - doorCenter[DOOR_TOP].x) < doorW/2)    entered = DOOR_TOP;
        if (doorActive[DOOR_BOTTOM] && hb.y + hb.height >= arena.y + arena.height - 4.0f && fabsf((hb.x + hb.width/2) - doorCenter[DOOR_BOTTOM].x) < doorW/2) entered = DOOR_BOTTOM;
        if (doorActive[DOOR_LEFT]   && hb.x <= arena.x + 4.0f                  && fabsf((hb.y + hb.height/2) - doorCenter[DOOR_LEFT].y) < doorW/2)   entered = DOOR_LEFT;
        if (doorActive[DOOR_RIGHT]  && hb.x + hb.width >= arena.x + arena.width - 4.0f   && fabsf((hb.y + hb.height/2) - doorCenter[DOOR_RIGHT].y) < doorW/2)  entered = DOOR_RIGHT;

        if (entered != NONE && change_node(dungeon, entered) != NULL)
        {
            SyncDoorsWithNode(dungeon->last_node);
            InitMonsters(&monsters); // Réinitialise les monstres pour la nouvelle salle
            InitBullets(&bullets);   // Nettoie les balles en cours

            // Replace le joueur devant la porte opposée
            if (entered == DOOR_TOP)    p.position = (Vector2){ screenWidth/2.0f - p.size/2, arena.y + arena.height - p.size - 10 };
            if (entered == DOOR_BOTTOM) p.position = (Vector2){ screenWidth/2.0f - p.size/2, arena.y - p.size/3 + 10 };
    if (entered == DOOR_LEFT)   p.position = (Vector2){ arena.x + arena.width - p.size*2/3 - 10, screenHeight/2.0f - p.size/2 };
    if (entered == DOOR_RIGHT)  p.position = (Vector2){ arena.x - p.size/3 + 10, screenHeight/2.0f - p.size/2 };
}


        if (PlayerTryShoot(&p)) FireBullet(&bullets, PlayerGunTip(&p), PlayerAim(&p));
        UpdateBullets(&bullets, dt, arena);
        UpdateMonsters(&monsters, &p, dt, arena);

        // Balle contre monstre : la balle disparaît, le monstre est blessé
        for (int i = 0; i < MAX_BULLETS; i++)
            if (bullets.list[i].active && HitMonster(&monsters, bullets.list[i].pos))
                bullets.list[i].active = false;

        // Monstre au contact : le joueur perd un pv (puis clignote, invulnérable)
        if (MonsterTouches(&monsters, PlayerHitbox(&p))) HurtPlayer(&p);

        // Exemples de contrôle
        if (IsKeyPressed(KEY_ONE))   SetDoor(DOOR_TOP, !doorActive[DOOR_TOP]);
        if (IsKeyPressed(KEY_TWO))   SetDoor(DOOR_BOTTOM, !doorActive[DOOR_BOTTOM]);
        if (IsKeyPressed(KEY_THREE)) SetDoor(DOOR_LEFT, !doorActive[DOOR_LEFT]);
        if (IsKeyPressed(KEY_FOUR))  SetDoor(DOOR_RIGHT, !doorActive[DOOR_RIGHT]);

        // Simuler un changement de pièce (touche C)
        if (IsKeyPressed(KEY_C))
        {
            ResetDoors();
            for (int i = 0; i < 4; i++) {
                int rd = rand()%2;
                if (rd ==  1) {
                    switch (rand() % 4) {
                        case 0: 
                            SetDoor(DOOR_TOP, !doorActive[DOOR_TOP]);
                        break;
                        case 1:  
                            SetDoor(DOOR_BOTTOM, !doorActive[DOOR_BOTTOM]);
                        break;
                        case 2:  
                            SetDoor(DOOR_LEFT, !doorActive[DOOR_LEFT]);
                        break;
                        case 3:  
                            SetDoor(DOOR_RIGHT, !doorActive[DOOR_RIGHT]);
                        break;
                    }
                }
            }
        }

        BeginDrawing();
            ClearBackground(RAYWHITE);

            // Fond en tuiles
            for (int y = 0; y < screenHeight; y += tileSize)
            {
                for (int x = 0; x < screenWidth; x += tileSize)
                {
                    DrawTexturePro(tile,
                        (Rectangle){ 0, 0, (float)tile.width, (float)tile.height },
                        (Rectangle){ (float)x, (float)y, (float)tileSize, (float)tileSize },
                        (Vector2){ 0, 0 },
                        0.0f,
                        FLOOR_TINT);
                }
            }

            // Un mur par côté, briques répétées
            DrawTiled(wall, (Rectangle){ 0, 0, (float)screenWidth, (float)wallThickness }, wallThickness, WALL_TINT);
            DrawTiled(wall, (Rectangle){ 0, (float)(screenHeight - wallThickness), (float)screenWidth, (float)wallThickness }, wallThickness, WALL_TINT);
            DrawTiled(wall, (Rectangle){ 0, 0, (float)wallThickness, (float)screenHeight }, wallThickness, WALL_TINT);
            DrawTiled(wall, (Rectangle){ (float)(screenWidth - wallThickness), 0, (float)wallThickness, (float)screenHeight }, wallThickness, WALL_TINT);

            // Dessine les portes actives
            for (int i = 0; i < DOOR_COUNT; i++)
            {
                if (doorActive[i])
                {
                    // dest positionné au centre, origin au milieu : la rotation se fait autour du centre
                    DrawTexturePro(door,
                        (Rectangle){ 0, 0, (float)door.width, (float)door.height },
                        (Rectangle){ doorCenter[i].x, doorCenter[i].y, doorW, doorH },
                        (Vector2){ doorW / 2.0f, doorH / 2.0f },
                        doorAngle[i],
                        WHITE);
                }
            }

            DrawMonsters(&monsters);
            DrawPlayer(&p);
            DrawBullets(&bullets);
            DrawText(TextFormat("PV : %d", p.hp), 10, 10, 20, RAYWHITE);

        EndDrawing();
    }

    UnloadMonsters(&monsters);
    UnloadTexture(p.gun);
    UnloadSkin(heroSkin);
    UnloadTexture(tile);
    UnloadTexture(wall);
    UnloadTexture(door);
    CloseWindow();
    return 0;
}
