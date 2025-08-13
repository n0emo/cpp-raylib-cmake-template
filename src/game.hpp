#pragma once

#include <raylib.h>

#include <prelude.hpp>

namespace game
{

struct Game
{
    u32 counter;
    Texture2D texture;
};

Game CreateGame();
void DestroyGame(Game &self);
void Update(Game &self);
void Draw(Game &self);

} // namespace game
