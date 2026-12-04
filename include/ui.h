#ifndef UI_H
#define UI_H

#include "raylib.h"
#include <stdbool.h>

typedef enum {
    SCREEN_MENU = 0,
    SCREEN_GAME
} GameScreen;

typedef struct {
    Rectangle playButton;
    bool isHovered;
} MenuUI;

MenuUI InitMenuUI(int screenWidth, int screenHeight);
bool UpdateMenuUI(MenuUI *ui); // Retourne true si on clique sur "Jouer"
void DrawMenuUI(const MenuUI *ui, int screenWidth, int screenHeight);

#endif // UI_H