#include "maps.h"
#include <stdlib.h>

Node *new_node(DoorSide origin){
    Node *node = malloc(sizeof(Node));

    return node;
}
Map *new_map(void){
    Map *map = malloc(sizeof(Map));

    return map;
}
