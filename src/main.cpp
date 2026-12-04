#include <cstdio>
#include <raylib.h>
#include <chrono>


#include "Automaton.hpp"

int width = 1080;
int height = 720;

bool paused = false;

Automaton gol(height / 4, width / 4);

signed long last_update = 0;

typedef void (*init_fun)(int rows, int cols, int *grille);

extern "C" void load_grid(init_fun init){
    init(gol.rows, gol.cols, gol.grid.data());

    cout << "Grille initialisée" << endl;
}


extern "C" void run_gol(rule_simple rule_fn, float freq)
{
    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags(FLAG_MSAA_4X_HINT);

    InitWindow(width, height, "RJMI");

    while (!WindowShouldClose())
    {

        if(IsKeyPressed(KEY_SPACE)) paused = !paused;
        if(IsKeyPressed(KEY_ENTER)) gol.step(rule_fn);

        BeginDrawing();
        ClearBackground(BLACK);

        gol.draw(Rectangle{0, 0, (float)width, (float)height});

        signed long now = std::chrono::duration_cast<std::chrono::milliseconds>(
                              std::chrono::steady_clock::now().time_since_epoch())
                              .count();
        if (now - last_update > freq * 1000 && !paused)
        {
            gol.step(rule_fn);
            last_update = now;
        }

        char txt[100];
        sprintf(txt, "FPS: %d Hz", GetFPS());
        DrawText(txt, 5, 5, 10, RED);

        EndDrawing();
    }

    CloseWindow();
}

int main(int argc, char *argv[])
{
    return 0;
}