#ifndef LABYRINTH_H
#define LABYRINTH_H

#include "raylib.h"
#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define TILE_SIZE 20
#define MAP_WIDTH 40
#define MAP_HEIGHT 30

typedef enum {
    WALL,
    FLOOR,
    DOOR_ACTIVE,
    DOOR_INACTIVE,
    UNREACHABLE
} Tile;

typedef struct {
    int x, y, w, h;
    bool reachable;
} Room;

extern Tile map[MAP_HEIGHT][MAP_WIDTH];
extern Room rooms[16];
extern int roomCount;

extern Vector2 playerPos;
extern float playerSpeed;
extern float playerRadius;

void ConnectRooms(Room a, Room b);
void PlaceDoor(int x, int y, bool active);
void GenerateDungeon(void);
void FindStartPosition(void);
bool IsPassable(int tileX, int tileY);
void UpdateGame(void);
void DrawGame(void);

#endif // LABYRINTH_H
