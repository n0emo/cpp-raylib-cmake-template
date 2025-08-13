#include <raylib.h>

#include <game.hpp>
#include <prelude.hpp>

int main()
{
    InitWindow(800, 480, "Raylib");
    defer(CloseWindow());

    SetTargetFPS(60);

    game::Game game = game::CreateGame();
    defer(DestroyGame(game));

    while (!WindowShouldClose())
    {
        game::Update(game);

        BeginDrawing();
        {
            ClearBackground(BLACK);
            game::Draw(game);
        }
        EndDrawing();
    }

    return 0;
}
