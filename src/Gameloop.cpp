#include <iostream>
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
    LOAD_MENU,
    CREDITS,
    EXIT
};

static void handleMainMenu(AppState& appState, bool& showQuitConfirm, char* nameBuffer, bool hasSave, bool& loadMenuFromInGame);
static void handleNameEntry(AppState& appState, Scene* rootScene, Scene*& activeScene, PlayerSave& playerSave, char* nameBuffer, size_t nameBufferSize);
static void handleInGameOverlay(AppState& appState, bool& showQuitConfirm, bool& hasSave, PlayerSave& playerSave, std::vector<PlayerSave>& saves);
static void handleGameLoop(AppState& appState, Scene*& activeScene, PlayerSave& playerSave, bool& showQuitConfirm, bool& hasSave, std::vector<PlayerSave>& saves);
static void handleLoadMenu(AppState& appState, Scene* rootScene, Scene*& activeScene, PlayerSave& playerSave, std::vector<PlayerSave>& saves, bool& hasSave, bool fromInGame);
static void handleCredits(AppState& appState);

// Takes root scene of the story tree.
// Owns the window lifetime. Returns the final PlayerSave vector
std::vector<PlayerSave> renderVisualNovel(Scene* rootScene, std::vector<PlayerSave> player_save)
{
    InitWindow(1280, 720, "Tyson House");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    rlImGuiSetup(true);
    InitAudioDevice();

    Music music = LoadMusicStream("assets/music.mp3");
    PlayMusicStream(music);
    LoadBackground("assets/img/test_bg_img.png");

    AppState   appState        = AppState::MAIN_MENU;
    Scene*     activeScene     = nullptr;
    PlayerSave playerSave      = {};
    bool       hasSave         = !player_save.empty();;
    bool       showQuitConfirm = false;

    static bool loadMenuFromInGame = false;

    static char nameBuffer[64] = {};

    while (!WindowShouldClose())
    {
        UpdateMusicStream(music);

        if (IsKeyPressed(KEY_F11))
            ToggleBorderlessWindowed();

        BeginDrawing();
        ClearBackground(BLACK);
        DrawBackground(GetScreenWidth(), GetScreenHeight());
        rlImGuiBegin();

        switch (appState)
        {
            case AppState::MAIN_MENU:
                handleMainMenu(appState, showQuitConfirm, nameBuffer, hasSave, loadMenuFromInGame);
                break;

            case AppState::NAME_ENTRY:
                handleNameEntry(appState, rootScene, activeScene,
                                playerSave, nameBuffer, sizeof(nameBuffer));
                break;

            case AppState::GAME_LOOP:
                handleGameLoop(appState, activeScene, playerSave,
                               showQuitConfirm, hasSave,
                               player_save);
                break;
            
            case AppState::LOAD_MENU:
            handleLoadMenu(appState, rootScene, activeScene, playerSave,
                        player_save, hasSave, false);
                break;

            case AppState::CREDITS:
                handleCredits(appState);
                break;

            case AppState::EXIT:
                goto done;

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

    return player_save;
}

static void handleMainMenu(AppState& appState, bool& showQuitConfirm,
                           char* nameBuffer, bool hasSave, bool& loadMenuFromInGame)
{
    showQuitConfirm = false;

    const int W = GetScreenWidth();
    const int H = GetScreenHeight();
    
    MainMenuAction menuAction = DrawMainMenu(W, H, hasSave);

    if (menuAction == MainMenuAction::NEW_GAME)
    {
        nameBuffer[0] = '\0';
        appState = AppState::NAME_ENTRY;
    }
    else if (menuAction == MainMenuAction::LOAD_GAME)
    {
        loadMenuFromInGame = false;
        appState = AppState::LOAD_MENU;
    }
    else if (menuAction == MainMenuAction::QUIT)
    {
        appState = AppState::EXIT;
    }
}

static void handleNameEntry(AppState& appState, Scene* rootScene,
                            Scene*& activeScene, PlayerSave& playerSave,
                            char* nameBuffer, size_t nameBufferSize)
{
    const int W = GetScreenWidth();
    const int H = GetScreenHeight();
    NameEntryAction nameAction = DrawNameEntry(W, H, nameBuffer, nameBufferSize);

    if (nameAction != NameEntryAction::CONFIRM)
        return;

    playerSave.player_name = nameBuffer;
    activeScene            = rootScene;
    playerSave.id_scene    = activeScene ? activeScene->id_scene : "";

    if (activeScene && !activeScene->background_image.empty())
        LoadBackground(activeScene->background_image);

    currentLine = 0;
    appState    = AppState::GAME_LOOP;
}

static void advanceScene(Scene*& activeScene, PlayerSave& playerSave,
                         AppState& appState, int choiceIndex)
{
    if (choiceIndex >= 0)
    {
        Scene* next = activeScene->choices[choiceIndex].next_scene;

        if (next == nullptr)
        {
            appState = AppState::CREDITS;
            return;
        }

        activeScene         = next;
        playerSave.id_scene = activeScene->id_scene;
        currentLine         = 0;

        if (!activeScene->background_image.empty())
            LoadBackground(activeScene->background_image);

        return;
    }

    currentLine++;

    if (currentLine >= (int)activeScene->line_scene.size())
    {
        currentLine = 0;

        if (activeScene->choices.empty())
            appState = AppState::CREDITS;
    }
}

static void handleInGameOverlay(AppState& appState, bool& showQuitConfirm,
                                bool& hasSave, PlayerSave& playerSave,
                                std::vector<PlayerSave>& saves)
{
    const int W = GetScreenWidth();

    if (!showQuitConfirm)
    {
        InGameMenuAction igAction = Display::DrawInGameMenu(W, hasSave);

        if (igAction == InGameMenuAction::SAVE)
        {
            bool found = false;
            for (auto& s : saves)
            {
                if (s.player_name == playerSave.player_name)
                {
                    s     = playerSave;
                    found = true;
                    break;
                }
            }
            if (!found)
                saves.push_back(playerSave);

            hasSave = true;
        }
        
        else if (igAction == InGameMenuAction::LOAD)
            appState = AppState::LOAD_MENU;
        
        else if (igAction == InGameMenuAction::QUIT)
            showQuitConfirm = true;
    }

    if (!showQuitConfirm)
        return;

    const int H = GetScreenHeight();
    QuitConfirmAction qca = Display::DrawQuitConfirm(W, H);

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

static Scene* FindSceneById(Scene* root, const std::string& id);
bool IsLastLine(const Scene* scene, int currentLine);
bool SceneHasChoices(const Scene* scene);

static void handleGameLoop(AppState& appState, Scene*& activeScene,
                           PlayerSave& playerSave, bool& showQuitConfirm,
                           bool& hasSave, std::vector<PlayerSave>& saves)
{
    if (!activeScene)
        return;

    const int W = GetScreenWidth();
    const int H = GetScreenHeight();

    int  choiceIndex  = -1;
    const bool showChoices = IsLastLine(activeScene, currentLine)
                          && SceneHasChoices(activeScene);
    bool advance = DrawDialogueBox(activeScene, W, H, &choiceIndex, showChoices);

    const bool spaceAdvanceable = IsKeyPressed(KEY_SPACE)
                               && !(IsLastLine(activeScene, currentLine)
                                    && SceneHasChoices(activeScene));
    if (spaceAdvanceable)
        advance = true;

    if (advance)
        advanceScene(activeScene, playerSave, appState, choiceIndex);

    handleInGameOverlay(appState, showQuitConfirm, hasSave, playerSave, saves);
}

static void handleLoadMenu(AppState& appState, Scene* rootScene,
                           Scene*& activeScene, PlayerSave& playerSave,
                           std::vector<PlayerSave>& saves, bool& hasSave,
                           bool fromInGame)
{
    const int W = GetScreenWidth();
    const int H = GetScreenHeight();

    int  selectedIndex   = -1;
    bool deleteRequested = false;

    LoadMenuAction result = Display::DrawLoadMenu(W, H, saves,
                                                  &selectedIndex,
                                                  &deleteRequested);

    // i genuinely can't tell what's wrong here...
    // why does delete and load not work??? why does their values not change????
    std::cout << "[[GAMELOADMENU]] : selectedIndex = " << selectedIndex << std::endl;
    std::cout << "[[GAMELOADMENU]] : deleteRequested = " << deleteRequested << std::endl;

    if (deleteRequested && selectedIndex >= 0
        && selectedIndex < (int)saves.size())
    {
        saves.erase(saves.begin() + selectedIndex);
        hasSave = !saves.empty();
        
        return;
    }

    if (result == LoadMenuAction::LOAD
        && selectedIndex >= 0
        && selectedIndex < (int)saves.size())
    {
        playerSave = saves[selectedIndex];

        Scene* found = FindSceneById(rootScene, playerSave.id_scene);
        if (found)
        {
            activeScene = found;
            currentLine = 0;

            if (!activeScene->background_image.empty())
                LoadBackground(activeScene->background_image);
        }
        else
        {
            activeScene         = rootScene;
            playerSave.id_scene = rootScene ? rootScene->id_scene : "";
            currentLine         = 0;
        }

        appState = AppState::GAME_LOOP;
        return;
    }

    // --- Back ---
    if (result == LoadMenuAction::BACK)
    {
        appState = fromInGame ? AppState::GAME_LOOP : AppState::MAIN_MENU;
    }
}

static void handleCredits(AppState& appState)
{
    const int W = GetScreenWidth();
    const int H = GetScreenHeight();

    if (DrawCredits(W, H))
    {
        currentLine = 0;
        appState    = AppState::MAIN_MENU;
    }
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