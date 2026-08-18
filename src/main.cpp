#include "raylib.h"

#include "Cloth.h"
#include "Config.h"

int main() {
    InitWindow(Config::ScreenWidth, Config::ScreenHeight, "Verlet Cloth");
    SetTargetFPS(Config::TargetFPS);

    Cloth cloth;
    float accumulator = 0.0f;

    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();

        // --- input --------------------------------------------------
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            cloth.BeginDrag(mouse);
        }
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && cloth.IsDragging()) {
            cloth.UpdateDrag(mouse);
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            cloth.EndDrag();
        }
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            cloth.TearAt(mouse, Config::MouseCutRadius);
        }
        if (IsKeyPressed(KEY_R)) cloth.Reset();
        if (IsKeyPressed(KEY_W)) cloth.ToggleWind();

        // --- fixed-timestep physics ----------------------------------
        // Decoupling physics from the render framerate keeps the Verlet
        // solver stable even if a frame spikes (window drag, alt-tab, etc).
        accumulator += GetFrameTime();
        accumulator = accumulator > 0.25f ? 0.25f : accumulator;  // avoid spiral of death
        while (accumulator >= Config::SubStepDt) {
            cloth.Update(Config::SubStepDt);
            accumulator -= Config::SubStepDt;
        }

        // --- draw ------------------------------------------------------
        BeginDrawing();
        ClearBackground({18, 18, 24, 255});

        cloth.Draw();

        int intact = cloth.ActiveConstraintCount();
        int total = cloth.TotalConstraintCount();

        DrawText("Verlet Cloth Simulation", 20, 20, 22, RAYWHITE);
        DrawText("Left-click drag: grab cloth", 20, 55, 16, LIGHTGRAY);
        DrawText("Right-click drag: tear cloth", 20, 75, 16, LIGHTGRAY);
        DrawText("[W] toggle wind    [R] reset", 20, 95, 16, LIGHTGRAY);

        DrawText(TextFormat("Wind: %s", cloth.WindEnabled() ? "ON" : "off"), 20, 130, 16,
                  cloth.WindEnabled() ? SKYBLUE : GRAY);
        DrawText(TextFormat("Threads intact: %d / %d", intact, total), 20, 150, 16, GRAY);
        DrawText(TextFormat("%d FPS", GetFPS()), 20, Config::ScreenHeight - 30, 16, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
