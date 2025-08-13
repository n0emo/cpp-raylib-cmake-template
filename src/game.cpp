#include "game.hpp"

#include <cstdio>

#include <raygui.h>

namespace game
{

void uiCounterButton(Game &self);
void uiCounterText(Game &self);

Game CreateGame()
{
    return Game{
        .counter = 0,
        .texture = LoadTexture("./assets/sky.jpg"),
    };
}

void DestroyGame(Game &self) { UnloadTexture(self.texture); }

void Update(Game &self)
{
    if (IsKeyPressed(KEY_SPACE))
    {
        self.counter += 1;
    }
}

void Draw(Game &self)
{
    DrawTexture(self.texture, 0, 0, WHITE);
    uiCounterButton(self);
    uiCounterText(self);
}

void uiCounterButton(Game &self)
{
    i32 w = GetScreenWidth();
    i32 h = GetScreenHeight();

    f32 width = 200;
    f32 height = 70;
    f32 x = (w - width) * 0.5;
    f32 y = (h - height) * 0.5 - 100;
    i32 fontSize = 16;

    Rectangle rect = {x, y, width, height};

    i32 prevFontSize = GuiGetStyle(DEFAULT, TEXT_SIZE);
    GuiSetStyle(DEFAULT, TEXT_SIZE, fontSize);
    defer(GuiSetStyle(DEFAULT, TEXT_SIZE, prevFontSize));

    if (GuiButton(rect, "Press me or SPACE"))
    {
        self.counter += 1;
    }
}

void uiCounterText(Game &self)
{
    i32 w = GetScreenWidth();
    i32 h = GetScreenHeight();
    i32 fontSize = 36;

    char buf[32];
    snprintf(buf, sizeof(buf), "Counter: %d", self.counter);

    i32 width = MeasureText(buf, fontSize);

    DrawText(buf, (w - width) * 0.5, (h - fontSize) * 0.5, fontSize, WHITE);
}

} // namespace game
