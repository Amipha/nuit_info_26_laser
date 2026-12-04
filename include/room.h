#ifndef ROOM_H
#define ROOM_H

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Les portes servent d'indice dans doors[] : elles vont de 0 à DOOR_COUNT - 1.
// NONE (pas de porte d'origine, première salle) reste hors du tableau.
typedef enum {
    NONE = -1,
    DOOR_TOP = 0,
    DOOR_BOTTOM,
    DOOR_LEFT,
    DOOR_RIGHT,
    DOOR_COUNT
} DoorSide;

typedef struct Node {
    DoorSide origin;
    bool doors[DOOR_COUNT];
    struct Node *last_node;
} Node;

typedef struct Map{
    int count;
    Node *last_node;
}Map;

// Function Prototypes
Node *new_node(DoorSide origin, Node *last_node);
Map *new_map(void);
Map *change_node(Map *map, DoorSide door);
void free_node(Node *node);
void free_map(Map *map);

#endif
