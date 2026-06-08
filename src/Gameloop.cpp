#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include "raylib.h"
#include "rlImGui.h"
#include "imgui.h"
#include "../include/Gameloop.hpp"
#include "../include/Display.hpp"
#include "../include/user_defined_data.hpp"
#include "../include/TreeNode.hpp"
#include "../include/Stack.hpp"
#include "../include/Queue.hpp"
#include "../include/Tree.hpp"
#include "../include/db_operations.hpp"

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

static void handleMainMenu(AppState& app_state, bool& show_quit_confirm, char* name_buffer, bool has_save, bool& load_menu_from_in_game);
static void handleNameEntry(AppState& app_state, dsa::Tree* scene_tree, dsa::PtrTreeNode& active_scene, dsa::Queue<global::TableLine>& playback_queue, global::PlayerSave& player_save, char* name_buffer, size_t name_buffer_size);
static void handleInGameOverlay(AppState& app_state, bool& show_quit_confirm, bool& has_save, global::PlayerSave& player_save, std::vector<global::PlayerSave>& saves, InGameMenuAction ig_action);
static void handleGameLoop(AppState& app_state, dsa::PtrTreeNode& active_scene, dsa::Queue<global::TableLine>& playback_queue, global::PlayerSave& player_save, bool& show_quit_confirm, bool& has_save, std::vector<global::PlayerSave>& saves, dsa::Stack<std::string>& history_stack, bool& show_history, Music music);
static void handleLoadMenu(AppState& app_state, dsa::Tree* scene_tree, dsa::PtrTreeNode& active_scene, dsa::Queue<global::TableLine>& playback_queue, global::PlayerSave& player_save, std::vector<global::PlayerSave>& saves, bool& has_save, bool from_in_game);
static void handleCredits(AppState& app_state);

// Rebuilds playback_queue as a fresh copy of the node's dialogue queue.
// Call this on every scene entry before any dequeuing.
static void rebuildPlaybackQueue(dsa::PtrTreeNode node, dsa::Queue<global::TableLine>& playback_queue)
{
    playback_queue = node->getDialogueQueue();
}

// Takes root scene of the story tree.
// Owns the window lifetime. Returns the final PlayerSave vector
std::vector<global::PlayerSave> renderVisualNovel(dsa::Tree* scene_tree, std::vector<global::PlayerSave> player_save)
{
    InitWindow(1280, 720, "Tyson House");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    rlImGuiSetup(true);
    InitAudioDevice();

    Music music = LoadMusicStream("assets/music.mp3");
    PlayMusicStream(music);
    LoadBackground("assets/img/dark_sky.jpg");

    AppState                      app_state             = AppState::MAIN_MENU;
    dsa::PtrTreeNode              active_scene          = nullptr;
    dsa::Queue<global::TableLine> playback_queue        = {};
    global::PlayerSave            player_save_current   = {};
    bool                          has_save              = !player_save.empty();
    bool                          show_quit_confirm     = false;
    dsa::Stack<std::string>       history_stack         = {};
    bool                          show_history          = false;

    static bool load_menu_from_in_game = false;

    static char name_buffer[30] = {};

    while (!WindowShouldClose())
    {
        UpdateMusicStream(music);

        if (IsKeyPressed(KEY_F11))
            ToggleBorderlessWindowed();

        BeginDrawing();
        ClearBackground(BLACK);
        DrawBackground(GetScreenWidth(), GetScreenHeight());
        rlImGuiBegin();

        // for reporting frame spikes
        float dt = GetFrameTime();
        if (dt > 0.05f) // over 50 ms
        {
            std::cout << "Spike: " << dt * 1000 << " ms\n";
        }

        switch (app_state)
        {
            case AppState::MAIN_MENU:
                    handleMainMenu(app_state, show_quit_confirm, name_buffer, has_save, load_menu_from_in_game);
                    break;

            case AppState::NAME_ENTRY:
                    handleNameEntry(app_state, scene_tree, active_scene,
                                    playback_queue, player_save_current,
                                    name_buffer, sizeof(name_buffer));
                    break;

            case AppState::GAME_LOOP:
                    handleGameLoop(app_state, active_scene, playback_queue,
                                player_save_current, show_quit_confirm,
                                has_save, player_save, history_stack, show_history, music);
                    break;
            
            case AppState::LOAD_MENU:
                    handleLoadMenu(app_state, scene_tree, active_scene,
                                playback_queue, player_save_current,
                                player_save, has_save, false);
                    break;

            case AppState::CREDITS:
                    handleCredits(app_state);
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
    if (current_bg.id != 0) UnloadTexture(current_bg);
    rlImGuiShutdown();
    CloseWindow();

    return player_save;
}

static void handleMainMenu(AppState& app_state, bool& show_quit_confirm,
                           char* name_buffer, bool has_save, bool& load_menu_from_in_game)
{
    show_quit_confirm = false;

    const int w = GetScreenWidth();
    const int h = GetScreenHeight();
    
    MainMenuAction menu_action = DrawMainMenu(w, h, has_save);

    if (menu_action == MainMenuAction::NEW_GAME)
    {
        name_buffer[0] = '\0';
        app_state = AppState::NAME_ENTRY;
    }
    else if (menu_action == MainMenuAction::LOAD_GAME)
    {
        load_menu_from_in_game = false;
        app_state = AppState::LOAD_MENU;
    }
    else if (menu_action == MainMenuAction::QUIT)
    {
        app_state = AppState::EXIT;
    }
}

static void handleNameEntry(AppState& app_state, dsa::Tree* scene_tree,
                            dsa::PtrTreeNode& active_scene,
                            dsa::Queue<global::TableLine>& playback_queue,
                            global::PlayerSave& player_save,
                            char* name_buffer, size_t name_buffer_size)
{
    const int w = GetScreenWidth();
    const int h = GetScreenHeight();
    NameEntryAction name_action = DrawNameEntry(w, h, name_buffer, name_buffer_size);

    if (name_action != NameEntryAction::CONFIRM)
        return;

    player_save.player_name = name_buffer;
    player_save.id          = player_save.player_name + "_" +
                              std::to_string(std::chrono::system_clock::now().time_since_epoch().count());

    active_scene            = scene_tree->getTreeNode();
    player_save.id_scene    = active_scene ? active_scene->getSceneID() : "";

    if (active_scene && !active_scene->getImageFilePath().empty())
        LoadBackground(active_scene->getImageFilePath());

    if (active_scene)
        rebuildPlaybackQueue(active_scene, playback_queue);

    app_state = AppState::GAME_LOOP;
}

static void advanceScene(dsa::PtrTreeNode& active_scene,
                         dsa::Queue<global::TableLine>& playback_queue,
                         global::PlayerSave& player_save,
                         AppState& app_state, int choice_index,
                         Music music /*audio stutter handler*/
                        )
{
    UpdateMusicStream(music);   // here to guard against audio crackle, just ignore it
    if (choice_index >= 0)
    {
        std::vector<dsa::Choice> choices = active_scene->getChoiceVector();
        dsa::PtrTreeNode next = choices[choice_index].nextScenePtr;
        UpdateMusicStream(music);   // here to guard against audio crackle, just ignore it

        if (next == nullptr)
        {
            UpdateMusicStream(music);   // here to guard against audio crackle, just ignore it
            app_state = AppState::CREDITS;
            return;
        }

        active_scene         = next;
        player_save.id_scene = active_scene->getSceneID();

        if (!active_scene->getImageFilePath().empty())
            UpdateMusicStream(music);   // here to guard against audio crackle, just ignore it
            LoadBackground(active_scene->getImageFilePath());

        rebuildPlaybackQueue(active_scene, playback_queue);
        return;
    }

    playback_queue.dequeue();

    if (playback_queue.isEmpty())
    {
        UpdateMusicStream(music);   // here to guard against audio crackle, just ignore it
        if (active_scene->getChoiceVector().empty())
            app_state = AppState::CREDITS;
    }
}

static void handleInGameOverlay(AppState& app_state, bool& show_quit_confirm,
                                bool& has_save, global::PlayerSave& player_save,
                                std::vector<global::PlayerSave>& saves,
                                InGameMenuAction ig_action)
{
        if (ig_action == InGameMenuAction::SAVE)
        {
                bool found = false;
                for (auto& s : saves)
                {
                        if (s.id == player_save.id)
                        {
                            s     = player_save;
                            found = true;
                            break;
                        }
                }
                if (!found)
                        saves.push_back(player_save);

                database::updatePlayerSave("assets/databases/visual_novel_DB.db", player_save);
                
                has_save = true;
        }
        else if (ig_action == InGameMenuAction::LOAD)
                app_state = AppState::LOAD_MENU;
        else if (ig_action == InGameMenuAction::QUIT)
                show_quit_confirm = true;

        if (!show_quit_confirm)
                return;

        const int w = GetScreenWidth();
        const int h = GetScreenHeight();
        QuitConfirmAction qca = Display::DrawQuitConfirm(w, h);

        if (qca == QuitConfirmAction::CONFIRM)
        {
                show_quit_confirm = false;
                app_state         = AppState::MAIN_MENU;
        }
        else if (qca == QuitConfirmAction::CANCEL)
        {
                show_quit_confirm = false;
        }
}

static dsa::PtrTreeNode findSceneById(dsa::PtrTreeNode root, const std::string& id);
static bool isQueueOnLastLine(const dsa::Queue<global::TableLine>& playback_queue);
static bool sceneHasChoices(dsa::PtrTreeNode scene);

static void handleGameLoop(AppState& app_state, dsa::PtrTreeNode& active_scene,
                           dsa::Queue<global::TableLine>& playback_queue,
                           global::PlayerSave& player_save, bool& show_quit_confirm,
                           bool& has_save, std::vector<global::PlayerSave>& saves,
                           dsa::Stack<std::string>& history_stack, bool& show_history, Music music)
{
    UpdateMusicStream(music);   // here to guard against audio crackle, just ignore it

        if (!active_scene)
                return;

        const int w = GetScreenWidth();
        const int h = GetScreenHeight();

        if (show_history)
        {
                HistoryMenuAction ha = Display::DrawHistoryMenu(w, h, history_stack);
                if (ha == HistoryMenuAction::BACK)
                        show_history = false;
                return;
        }

        int        choice_index = -1;
        const bool show_choices = isQueueOnLastLine(playback_queue)
                               && sceneHasChoices(active_scene);

        const std::string        line_text = playback_queue.peek().bodyText;
        const std::vector<dsa::Choice> choices   = active_scene->getChoiceVector();

        bool advance = DrawDialogueBox(line_text, choices, w, h, &choice_index, show_choices);

        const bool space_advanceable = IsKeyPressed(KEY_SPACE)
                                && !(isQueueOnLastLine(playback_queue)
                                     && sceneHasChoices(active_scene));
        if (space_advanceable)
                advance = true;

        if (advance)
        {
                UpdateMusicStream(music);   // here to guard against audio crackle, just ignore it
                history_stack.push(line_text);
                advanceScene(active_scene, playback_queue, player_save, app_state, choice_index, music);
        }

        InGameMenuAction ig_action = InGameMenuAction::NONE;
        if (!show_quit_confirm)
                ig_action = Display::DrawInGameMenu(w, has_save);

        if (ig_action == InGameMenuAction::HISTORY)
                show_history = true;

        handleInGameOverlay(app_state, show_quit_confirm, has_save, player_save, saves, ig_action);
}

static void handleLoadMenu(AppState& app_state, dsa::Tree* scene_tree,
                           dsa::PtrTreeNode& active_scene,
                           dsa::Queue<global::TableLine>& playback_queue,
                           global::PlayerSave& player_save,
                           std::vector<global::PlayerSave>& saves, bool& has_save,
                           bool from_in_game)
{
    const int w = GetScreenWidth();
    const int h = GetScreenHeight();

    int  selected_index   = -1;
    bool delete_requested = false;

    LoadMenuAction result = Display::DrawLoadMenu(w, h, saves,
                                                  &selected_index,
                                                  &delete_requested);

    if (delete_requested && selected_index >= 0
        && selected_index < (int)saves.size())
    {
        saves.erase(saves.begin() + selected_index);
        has_save = !saves.empty();
        
        return;
    }

    if (result == LoadMenuAction::LOAD
        && selected_index >= 0
        && selected_index < (int)saves.size())
    {
        player_save = saves[selected_index];

        dsa::PtrTreeNode found = findSceneById(scene_tree->getTreeNode(), player_save.id_scene);
        if (found)
        {
            active_scene = found;

            if (!active_scene->getImageFilePath().empty())
                LoadBackground(active_scene->getImageFilePath());
        }
        else
        {
            active_scene         = scene_tree->getTreeNode();
            player_save.id_scene = active_scene ? active_scene->getSceneID() : "";
        }

        rebuildPlaybackQueue(active_scene, playback_queue);
        app_state = AppState::GAME_LOOP;
        return;
    }

    if (result == LoadMenuAction::BACK)
    {
        app_state = from_in_game ? AppState::GAME_LOOP : AppState::MAIN_MENU;
    }
}

static void handleCredits(AppState& app_state)
{
    const int w = GetScreenWidth();
    const int h = GetScreenHeight();

    if (DrawCredits(w, h))
    {
        app_state = AppState::MAIN_MENU;
    }
}

// Recursively search the scene tree for a id_scene that matches id.
// Returns nullptr if not found.
static dsa::PtrTreeNode findSceneById(dsa::PtrTreeNode root, const std::string& id)
{
    if (!root) return nullptr;
    if (root->getSceneID() == id) return root;

    for (const auto& choice : root->getChoiceVector())
    {
        dsa::PtrTreeNode found = findSceneById(choice.nextScenePtr, id);
        if (found) return found;
    }
    return nullptr;
}

// checks if the playback queue is on its last remaining line
// used by dialogue display
static bool isQueueOnLastLine(const dsa::Queue<global::TableLine>& playback_queue)
{
    // peek the front, if after a hypothetical dequeue the queue would be empty,
    // this is the last line. We detect this by checking isEmpty() won't hold now
    // but would after one dequeue: i.e. there is exactly one element.
    // Since Queue has no size(), we use a copy to check.
    dsa::Queue<global::TableLine> probe = playback_queue;
    probe.dequeue();
    return probe.isEmpty();
}

// self explanatory name, i think
static bool sceneHasChoices(dsa::PtrTreeNode scene)
{ return !scene->getChoiceVector().empty(); }


} // namespace Renderer