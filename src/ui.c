#include "ui.h"

MenuUI InitMenuUI(int screenWidth, int screenHeight)
{
    MenuUI ui;
    float btnWidth = 220.0f;
    float btnHeight = 60.0f;
    ui.playButton = (Rectangle){
        (screenWidth - btnWidth) / 2.0f,
        (screenHeight - btnHeight) / 2.0f,
        btnWidth,
        btnHeight
    };
    ui.isHovered = false;
    return ui;
}

bool UpdateMenuUI(MenuUI *ui)
{
    Vector2 mouse = GetMousePosition();
    ui->isHovered = CheckCollisionPointRec(mouse, ui->playButton);
    return ui->isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void DrawMenuUI(const MenuUI *ui, int screenWidth, int screenHeight)
{
    ClearBackground((Color){ 25, 25, 35, 255 });

    // Rectangle du bouton (éclairci au survol)
    Color btnColor = ui->isHovered ? (Color){ 90, 170, 90, 255 } : (Color){ 60, 130, 60, 255 };
    DrawRectangleRec(ui->playButton, btnColor);
    DrawRectangleLinesEx(ui->playButton, 3, RAYWHITE);

    // Texte "Jouer" centré dans le rectangle
    const char *text = "Jouer";
    int fontSize = 30;
    int textWidth = MeasureText(text, fontSize);
    int textX = (int)(ui->playButton.x + (ui->playButton.width - textWidth) / 2);
    int textY = (int)(ui->playButton.y + (ui->playButton.height - fontSize) / 2);

    DrawText(text, textX, textY, fontSize, RAYWHITE);
}