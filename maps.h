#ifndef MAPS_H
#define MAPS_H

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    NONE = -1,
    DOOR_TOP = 0,
    DOOR_BOTTOM,
    DOOR_LEFT,
    DOOR_RIGHT,
    DOOR_COUNT
} DoorSide;

typedef struct Node {
    struct Node *haut;
    struct Node *bas;
    struct Node *gauche;
    struct Node *droite;
} Node;

typedef struct Map{
    int count;      // pas d'initialisation dans une struct en C
    Node *node;
}Map;

Node *new_node(DoorSide origin);
Map *new_map(void);




#endif
