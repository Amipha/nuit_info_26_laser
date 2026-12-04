#include "room.h"

#include <stdbool.h>
#include <stdlib.h>

Node *new_node(DoorSide origin, Node *last_node)
{
    if (origin < NONE || origin >= DOOR_COUNT) {
        return NULL;
    }

    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return NULL;
    }

    node->origin = origin;
    node->last_node = last_node;

    int open_doors = 0;

    for (int i = 0; i < DOOR_COUNT; i++) {
        if (i == origin) {
            node->doors[i] = false;
            continue;
        }

        node->doors[i] = (rand() % 2) != 0;
        if (node->doors[i]) {
            open_doors++;
        }
    }

    /* Garantit au moins une porte ouverte autre que celle d'origine. */
    if (open_doors == 0) {
        int door;
        do {
            door = rand() % DOOR_COUNT;
        } while (door == origin);

        node->doors[door] = true;
    }

    return node;
}

Map *new_map(void)
{
    Map *map = malloc(sizeof *map);
    if (map == NULL) {
        return NULL;
    }

    map->count = 1;
    map->last_node = new_node(NONE, NULL);

    if (map->last_node == NULL) {
        free(map);
        return NULL;
    }

    return map;
}

Map *change_node(Map *map, DoorSide door)
{
    if (map == NULL || map->last_node == NULL) {
        return NULL;
    }

    /* Refuse de traverser une porte fermée. */
    if (door < 0 || door >= DOOR_COUNT || !map->last_node->doors[door]) {
        return NULL;
    }

    Node *next_node = new_node(door, map->last_node);
    if (next_node == NULL) {
        return NULL;
    }

    map->last_node = next_node;
    map->count++;

    return map;
}

void free_node(Node *node)
{
    free(node);
}

void free_map(Map *map)
{
    if (map == NULL) {
        return;
    }

    Node *current = map->last_node;
    while (current != NULL) {
        Node *previous = current->last_node;
        free_node(current);
        current = previous;
    }

    free(map);
}
