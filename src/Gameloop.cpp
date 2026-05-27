#include <cmath>
#include <string>
#include <vector>
#include "raylib.h"
#include "rlImGui.h"
#include "imgui.h"
#include "../include/renderer.hpp" // holy libraries..

// global variables to track dksmewql
static Texture2D currentBg    = { 0 };
static int       currentLine  = 0;
static int       currentScene = 0;

static void LoadBackground(const std::string& path);
static void DrawBackground(int W, int H);
static bool DrawDialogueBox(const std::vector<std::string>& lines, int W, int H);

// takes scenes and backgrounds as vectors
// purely for first iteration testing, doesn't even have choices
// obviously subject to change later
int Renderer::renderVisualNovel(
            const std::vector<std::vector<std::string>>& scenes,
            const std::vector<std::string>& backgrounds
)
{
        InitWindow(1280, 720, "Dost thou know?");
        SetTargetFPS(60);
        rlImGuiSetup(true);

        if (!backgrounds.empty())
                LoadBackground(backgrounds[0]);

        InitAudioDevice();
        const char* fileMusic = "assets/music.mp3";
        Music music = LoadMusicStream(fileMusic);
        PlayMusicStream(music);

        // entire game loop will be here
        while (!WindowShouldClose())
        {
                UpdateMusicStream(music);

                int W = GetScreenWidth();
                int H = GetScreenHeight();

                if (IsKeyPressed(KEY_F11))
                        ToggleBorderlessWindowed();

                BeginDrawing();
                ClearBackground(BLACK);

                DrawBackground(W, H);

                rlImGuiBegin();

                const std::vector<std::string>& lines = scenes[currentScene];

                bool advance = DrawDialogueBox(lines, W, H);

                if (advance || IsKeyPressed(KEY_SPACE))
                {
                        currentLine++;

                        // advances scene when no more lines
                        if (currentLine >= (int)lines.size())
                        {
                                currentLine = 0;
                                currentScene++;

                                // advances background when scene advances
                                if (currentScene < (int)backgrounds.size())
                                        LoadBackground(backgrounds[currentScene]);

                                // quit program when no more scenes
                                if (currentScene >= (int)scenes.size())
                                        break;
                        }
                }

                rlImGuiEnd();
                EndDrawing();
        }

        UnloadMusicStream(music);
        CloseAudioDevice();

        if (currentBg.id != 0) UnloadTexture(currentBg);
        rlImGuiShutdown();
        CloseWindow();

        return 0;
}

// loads background image into currentBg
static void LoadBackground(const std::string& path)
{
        if (currentBg.id != 0)
                UnloadTexture(currentBg);

        currentBg = LoadTexture(path.c_str());
}

// draw the background image according to current window size 
static void DrawBackground(int W, int H)
{
        if (currentBg.id != 0)
                DrawTexturePro(currentBg,
                        { 0, 0, (float)currentBg.width, (float)currentBg.height },
                        { 0, 0, (float)W, (float)H },
                        { 0, 0 }, 0.0f, WHITE);
        else
                DrawRectangleGradientV(0, 0, W, H,
                        { 20, 20, 40, 255 }, { 60, 30, 80, 255 });
}

// for drawing the dialogue boxes
// it's a bit like html css, very long code for very simple effect
static bool DrawDialogueBox(const std::vector<std::string>& lines, int W, int H)
{
        const float boxH = 200.0f;
        const float padX = 40.0f;
        const float boxY = (float)H - boxH - 20.0f;
        const float boxW = (float)W - padX * 2.0f;

        bool advanced = false;

        ImGui::SetNextWindowPos ({ padX, boxY }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ boxW, boxH }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        // sets the dialogue box window so it has these properties (self explanatory i'd say)
        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar   | ImGuiWindowFlags_NoResize  |
                ImGuiWindowFlags_NoMove       | ImGuiWindowFlags_NoScrollbar|
                ImGuiWindowFlags_NoCollapse   | ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowRounding, 12.0f);
        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 28.0f, 22.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg, { 0.17f, 0.14f, 0.1f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Border,   { 0.55f,  0.45f,  0.32f,  1.0f  });

        ImGui::Begin("##dialogue", nullptr, flags);

        ImGui::PushStyleColor(ImGuiCol_Text, { 0.94f, 0.88f, 0.78f, 1.0f });
        ImGui::SetWindowFontScale(1.25f);
        ImGui::TextWrapped("%s", lines[currentLine].c_str());
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleColor();

        if (ImGui::InvisibleButton("##advance", { (float)W, (float)H }))
                advanced = true;

        ImGui::End();
        ImGui::PopStyleColor(2);
        ImGui::PopStyleVar(2);

        return advanced;
}


/*
struct SceneTreeNode {
    const char* scene_id; // for easy traversal testing
    std::string / const char* background images;
    LineQueue dialogues;
    ChoiceVector choices;
    std::vector<SceneTreeNode>* next_scenes;
};
*/

/*

*/

/*
int renderVisualNovel(
                      const std::vector<std::vector<std::string>>& scenes,
                      const std::vector<std::string>& backgrounds
)
{
    InitWindow(1280, 720, "Dost thou know?");
    SetTargetFPS(60);
    rlImGuiSetup(true);

    if (!backgrounds.empty())
        LoadBackground(backgrounds[0]);

    InitAudioDevice();
    const char* fileMusic = "assets/music.mp3";
    Music music = LoadMusicStream(fileMusic);
    PlayMusicStream(music);

    // entire game loop will be here
    while (!WindowShouldClose())
    {
        UpdateMusicStream(music);

        int W = GetScreenWidth();
        int H = GetScreenHeight();

        if (IsKeyPressed(KEY_F11))
            ToggleBorderlessWindowed();

        BeginDrawing();
        ClearBackground(BLACK);

        DrawBackground(W, H);

        rlImGuiBegin();

        const std::vector<std::string>& lines = scenes[currentScene];

        bool advance = DrawDialogueBox(lines, W, H);

        if (advance || IsKeyPressed(KEY_SPACE))
        {
            currentLine++;

            // advances scene when no more lines
            if (currentLine >= (int)lines.size())
            {
                currentLine = 0;
                currentScene++;

                // advances background when scene advances
                if (currentScene < (int)backgrounds.size())
                    LoadBackground(backgrounds[currentScene]);

                // quit program when no more scenes
                if (currentScene >= (int)scenes.size())
                    break;
            }
        }

        rlImGuiEnd();
        EndDrawing();
    }

    UnloadMusicStream(music);
    CloseAudioDevice();

    if (currentBg.id != 0) UnloadTexture(currentBg);
    rlImGuiShutdown();
    CloseWindow();

    return 0;
}
*/