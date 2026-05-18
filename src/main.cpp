#include "raylib.h"
#include "rlImGui.h"
#include "imgui.h"
#include "sqlite3.h"
#include "../include/db_operations.hpp"

// very basic demonstration of raylib and imgui

int main() 
{
    InitWindow(1280, 720, "Visual Novel");
    SetTargetFPS(60);
    rlImGuiSetup(true);

    while (!WindowShouldClose()) 
    {
        BeginDrawing();
        ClearBackground(DARKGRAY);

        DrawText("Hello Raylib!", 400, 100, 30, WHITE);
        
        rlImGuiBegin();

            ImGui::Begin("My Panel");
                ImGui::Text("Hello ImGui!");
            ImGui::End();

        rlImGuiEnd();

        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();
    return 0;
}