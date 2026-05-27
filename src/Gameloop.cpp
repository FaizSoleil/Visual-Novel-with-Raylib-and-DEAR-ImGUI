#include <cmath>
#include <string>
#include <vector>
#include "raylib.h"
#include "rlImGui.h"
#include "imgui.h"
#include "../include/Gameloop.hpp"
#include "../include/Display.hpp"

using namespace Display;

namespace Gameloop {

// enums used by main game loop
enum class AppState
{
    MAIN_MENU,
    NAME_ENTRY,
    GAME_LOOP,
    CREDITS,
};

static Scene* FindSceneById(Scene* root, const std::string& id);
bool IsLastLine(const Scene* scene, int currentLine);
bool SceneHasChoices(const Scene* scene);

// Takes root scene of the story tree.
// Owns the window lifetime. Returns the final PlayerSave
// TODO: also takes savefile as parameter and returns multiple playersave
// at the moment, the program is flawed since it can only save ONE player data at its runtime
// also may be worth refactoring the code so it's a biit easier on the eyes. just look at the nested brackets!
PlayerSave renderVisualNovel(Scene* rootScene)
{
    // initializating....
    InitWindow(1280, 720, "Dost thou know?");
    SetTargetFPS(60);

    SetExitKey(KEY_NULL); // disable ESC closing the window, we handle quit ourselves

    rlImGuiSetup(true);
    InitAudioDevice();

    Music music = LoadMusicStream("assets/music.mp3");
    PlayMusicStream(music);    
    LoadBackground("assets/img/test_bg_img.png");

    // states checked during runtime
    AppState   appState         = AppState::MAIN_MENU;
    Scene*     activeScene      = nullptr;
    PlayerSave playerSave       = {};
    bool       hasSave          = 0; // to be implemented
    bool       showQuitConfirm  = false;

    static char nameBuffer[64] = {};

    while (!WindowShouldClose())
    {
        UpdateMusicStream(music);

        const int W = GetScreenWidth();
        const int H = GetScreenHeight();

        if (IsKeyPressed(KEY_F11))
            ToggleBorderlessWindowed();

        BeginDrawing();
        ClearBackground(BLACK);
        DrawBackground(W, H);
        rlImGuiBegin();


        switch (appState)
        {
                case AppState::MAIN_MENU:
                {
                        showQuitConfirm = false;

                        MainMenuAction menuAction = DrawMainMenu(W, H, hasSave);

                        if (menuAction == MainMenuAction::NEW_GAME)
                        {
                                nameBuffer[0] = '\0';
                                appState = AppState::NAME_ENTRY;
                        }
                        else if (menuAction == MainMenuAction::LOAD_GAME) // make a dummy data of this, for testing
                        {
                                // to be implemented
                        }
                        else if (menuAction == MainMenuAction::QUIT)
                                goto done;
                        break;
                }

                case AppState::NAME_ENTRY:
                {
                        NameEntryAction nameAction = DrawNameEntry(W, H, nameBuffer, sizeof(nameBuffer));

                        if (nameAction == NameEntryAction::CONFIRM)
                        {
                                playerSave.player_name = nameBuffer;
                                activeScene            = rootScene;
                                playerSave.id_scene    = activeScene ? activeScene->id_scene : "";

                                if (activeScene && !activeScene->background_image.empty())
                                LoadBackground(activeScene->background_image);

                                currentLine = 0;
                                appState    = AppState::GAME_LOOP;
                        }
                        break;
                }

                case AppState::GAME_LOOP:
                {
                        if (activeScene)
                        {
                                int  choiceIndex = -1;
                                const bool showChoices = IsLastLine(activeScene, currentLine) && SceneHasChoices(activeScene);
                                bool advance = DrawDialogueBox(activeScene, W, H, &choiceIndex, showChoices);

                                if (IsKeyPressed(KEY_SPACE) && !(IsLastLine(activeScene, currentLine) && SceneHasChoices(activeScene)))
                                advance = true;

                                if (advance)
                                {
                                if (choiceIndex >= 0)
                                {
                                        Scene* next = activeScene->choices[choiceIndex].next_scene;

                                        if (next == nullptr) // if leaf of tree, proceeds to credit
                                                appState = AppState::CREDITS;
                                        else
                                        {
                                        activeScene         = next;
                                        playerSave.id_scene = activeScene->id_scene;
                                        currentLine         = 0;

                                        if (!activeScene->background_image.empty())
                                                LoadBackground(activeScene->background_image);
                                        }
                                }
                                else
                                {
                                        // Advance dialogue line; move to credits if the scene is exhausted
                                        currentLine++;

                                        if (currentLine >= (int)activeScene->line_scene.size())
                                        {
                                        currentLine = 0;

                                        if (activeScene->choices.empty())
                                                appState = AppState::CREDITS;
                                        }
                                }
                                }

                                // In-game overlay menu (hidden while quit confirm is open)
                                if (!showQuitConfirm)
                                {
                                InGameMenuAction igAction = DrawInGameMenu(W, hasSave);

                                if (igAction == InGameMenuAction::SAVE)
                                {
                                        // to be implemented
                                }
                                else if (igAction == InGameMenuAction::LOAD)
                                {
                                        // to be implemented
                                }
                                else if (igAction == InGameMenuAction::QUIT)
                                {
                                        showQuitConfirm = true;
                                }
                                }

                                // Quit confirmation popup
                                if (showQuitConfirm)
                                {
                                QuitConfirmAction qca = DrawQuitConfirm(W, H);

                                if (qca == QuitConfirmAction::CONFIRM)
                                {
                                        showQuitConfirm = false;
                                        currentLine     = 0;
                                        appState        = AppState::MAIN_MENU;
                                }
                                else if (qca == QuitConfirmAction::CANCEL)
                                {
                                        showQuitConfirm = false;
                                }
                                }
                        }
                        break;
                }

                case AppState::CREDITS:
                {
                        // this shit loads every frame and im too conked out to fix it
                        // if (appState == AppState::CREDITS)
                        //         LoadBackground("assets/img/test_credit.png");
                        if (DrawCredits(W, H))
                        {
                                currentLine = 0;
                                appState    = AppState::MAIN_MENU;
                        }
                        break;
                }
                default: break;
        }

        rlImGuiEnd();
        EndDrawing();
    }

    done:

    UnloadMusicStream(music);
    CloseAudioDevice();

    if (currentBg.id != 0) UnloadTexture(currentBg);
    rlImGuiShutdown();
    CloseWindow();

    return playerSave;
}


// Recursively search the scene tree for a id_scene that matches id.
// Returns nullptr if not found.
static Scene* FindSceneById(Scene* root, const std::string& id)
{
    if (!root) return nullptr;
    if (root->id_scene == id) return root;

    for (auto& choice : root->choices)
    {
        Scene* found = FindSceneById(choice.next_scene, id);
        if (found) return found;
    }
    return nullptr;
}

// checks if the current line is the last line
// used by dialogue display
bool IsLastLine(const Scene* scene, int currentLine) 
{ 
        return currentLine >= (int)scene->line_scene.size() - 1; 
}

// self explanatory name, i think
bool SceneHasChoices(const Scene* scene)
{ 
        return !scene->choices.empty(); 
}


} // namespace Renderer