#include <string>
#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"
#include "../include/Display.hpp"
#include "../include/Gameloop.hpp"

// don't ask me how ANY of these work --soleil
// all images by rotata from pixiv, my deepest gratitude to them, obviously will be replaced later down the line

namespace Display {
    
Texture2D currentBg = {0};
int currentLine = 0;   // current dialogue line index within the active scene

// loads background image
void LoadBackground(const std::string& path)
{
        if (currentBg.id != 0)
                UnloadTexture(currentBg);

        currentBg = LoadTexture(path.c_str());
}

// draw currentBg stretched to fill the window
// draw white background if no image
void DrawBackground(int W, int H)
{
        if (currentBg.id != 0)
                DrawTexturePro(currentBg,
                        { 0, 0, (float)currentBg.width, (float)currentBg.height },
                        { 0, 0, (float)W, (float)H },
                        { 0, 0 }, 0.0f, WHITE);
        else
            DrawRectangleGradientV(0, 0, W, H,
                    { 255, 255, 255, 255 }, { 255, 255, 255, 255 });
}

// display main menu
MainMenuAction DrawMainMenu(int W, int H, bool hasSave)
{    
        MainMenuAction action = MainMenuAction::NONE;

        const float winW = 340.0f;
        const float winH = hasSave ? 220.0f : 180.0f;
        DrawText("INTO THE DEPTHS OF T-HOUSE", W / 15.0f, H * 0.5f - 200.0f, 70, BLACK);
        ImGui::SetNextWindowPos ({ (W - winW) * 0.5f, (H - winH) * 0.5f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ winW, winH }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize  |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 30.0f, 28.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.10f, 0.08f, 0.07f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.30f, 0.22f, 0.14f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.45f, 0.33f, 0.20f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.42f, 0.25f, 1.0f });

        ImGui::Begin("##mainmenu", nullptr, flags);

        ImGui::SetWindowFontScale(1.4f);
        // ImGui::Text("INTO THE DEPTHS OF T-HOUSE");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        const float btnW = winW - 60.0f;

        if (ImGui::Button("New Game", { btnW, 36.0f }))
                action = MainMenuAction::NEW_GAME;

        if (!hasSave)
        {
                ImGui::BeginDisabled();
                ImGui::Button("Load Game", { btnW, 36.0f });
                ImGui::EndDisabled();
        }
        else
        {
                if (ImGui::Button("Load Game", { btnW, 36.0f }))
                        action = MainMenuAction::LOAD_GAME;
        }

        if (ImGui::Button("Quit", { btnW, 36.0f }))
                action = MainMenuAction::QUIT;

        ImGui::End();
        ImGui::PopStyleColor(4);
        ImGui::PopStyleVar(1);

        return action;
}

// display menu during main game loop
InGameMenuAction DrawInGameMenu(int W, bool hasSave)
{
        InGameMenuAction action = InGameMenuAction::NONE;

        const float winW   = 160.0f;
        const float winH   = hasSave ? 154.0f : 120.0f;
        const float margin = 16.0f;

        ImGui::SetNextWindowPos ({ (float)W - winW - margin, margin }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ winW, winH }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(0.85f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 12.0f, 12.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.10f, 0.08f, 0.07f, 0.85f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.28f, 0.20f, 0.12f, 1.0f  });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.42f, 0.30f, 0.18f, 1.0f  });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.52f, 0.38f, 0.22f, 1.0f  });

        ImGui::Begin("##ingamemenu", nullptr, flags);

        const float btnW = winW - 24.0f;

        if (ImGui::Button("Save", { btnW, 30.0f }))
                action = InGameMenuAction::SAVE;

        if (!hasSave)
        {
                ImGui::BeginDisabled();
                ImGui::Button("Load", { btnW, 30.0f });
                ImGui::EndDisabled();
        }
        else
        {
                if (ImGui::Button("Load", { btnW, 30.0f }))
                        action = InGameMenuAction::LOAD;
        }

        if (ImGui::Button("Quit", { btnW, 30.0f }))
                action = InGameMenuAction::QUIT;

        ImGui::End();
        ImGui::PopStyleColor(4);
        ImGui::PopStyleVar(1);

        return action;
}

// quit confirm window
QuitConfirmAction DrawQuitConfirm(int W, int H)
{
        QuitConfirmAction action = QuitConfirmAction::NONE;

        const float winW = 300.0f;
        const float winH = 120.0f;
        ImGui::SetNextWindowPos ({ (W - winW) * 0.5f, (H - winH) * 0.5f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ winW, winH }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 24.0f, 20.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.12f, 0.10f, 0.08f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.30f, 0.22f, 0.14f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.45f, 0.33f, 0.20f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.42f, 0.25f, 1.0f });

        ImGui::Begin("##quitconfirm", nullptr, flags);

        ImGui::TextWrapped("Quit to main menu? Unsaved progress will be lost.");
        ImGui::Spacing();

        const float halfW = (winW - 48.0f - 8.0f) * 0.5f;

        if (ImGui::Button("Yes", { halfW, 30.0f }))
                action = QuitConfirmAction::CONFIRM;

        ImGui::SameLine(0.0f, 8.0f);

        if (ImGui::Button("No", { halfW, 30.0f }))
                action = QuitConfirmAction::CANCEL;

        ImGui::End();
        ImGui::PopStyleColor(4);
        ImGui::PopStyleVar(1);

        return action;
}

// returns true when player click to return to the main menu
bool DrawCredits(int W, int H)
{

        // TODO: replace with actual credit content
        const char* line1 = "THAT\"S ALL";
        const char* line2 = "Click anywhere or press Space to return";

        int text1W = MeasureText(line1, 40);
        int text2W = MeasureText(line2, 20);

        DrawText(line1, (W - text1W) / 2, H / 2 - 40, 40, BLACK);
        DrawText(line2, (W - text2W) / 2, H / 2 + 20, 20, DARKGRAY);

        return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_SPACE);
}

// accursed dialogue box
bool DrawDialogueBox(const Gameloop::Scene* scene, int W, int H, int* choiceIndexOut, bool showChoices)
{
        const float boxH = 200.0f;
        const float padX = 40.0f;
        const float boxY = (float)H - boxH - 20.0f;
        const float boxW = (float)W - padX * 2.0f;

        bool advanced   = false;
        *choiceIndexOut = -1;

        ImGui::SetNextWindowPos ({ padX, boxY }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ boxW, boxH }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar    | ImGuiWindowFlags_NoResize     |
                ImGuiWindowFlags_NoMove        | ImGuiWindowFlags_NoScrollbar  |
                ImGuiWindowFlags_NoCollapse    | ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 28.0f, 22.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.17f, 0.14f, 0.10f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Border,        { 0.55f, 0.45f, 0.32f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.30f, 0.22f, 0.14f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.45f, 0.33f, 0.20f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.42f, 0.25f, 1.0f });

        ImGui::Begin("##dialogue", nullptr, flags);

        ImGui::PushStyleColor(ImGuiCol_Text, { 0.94f, 0.88f, 0.78f, 1.0f });
        ImGui::SetWindowFontScale(1.25f);
        ImGui::TextWrapped("%s", scene->line_scene[currentLine].c_str());
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleColor();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        if (showChoices)
        {
                for (int i = 0; i < (int)scene->choices.size(); i++)
                {
                        if (ImGui::Button(scene->choices[i].body_text.c_str(), { boxW - 56.0f, 28.0f }))
                        {
                                *choiceIndexOut = i;
                                advanced = true;
                        }
                }
        }
        else
        {
            if (ImGui::InvisibleButton("##advance", { boxW - 56.0f, 32.0f }))
                    advanced = true;
        }

        ImGui::End();
        ImGui::PopStyleColor(5);
        ImGui::PopStyleVar(1);

        return advanced;
}

// 
NameEntryAction DrawNameEntry(int W, int H, char* nameBuffer, int bufSize)
{
        NameEntryAction action = NameEntryAction::NONE;

        const float winW = 360.0f;
        const float winH = 150.0f;
        ImGui::SetNextWindowPos ({ (W - winW) * 0.5f, (H - winH) * 0.5f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ winW, winH }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 28.0f, 22.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.10f, 0.08f, 0.07f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.30f, 0.22f, 0.14f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.45f, 0.33f, 0.20f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.42f, 0.25f, 1.0f });

        ImGui::Begin("##nameentry", nullptr, flags);

        ImGui::Text("Enter your name:");
        ImGui::Spacing();

        if (ImGui::IsWindowAppearing())
                ImGui::SetKeyboardFocusHere();

        // lambda to constrain to player name input
        auto nameFilter = [](ImGuiInputTextCallbackData* data) -> int {
        ImWchar c = data->EventChar;
        bool allowed = (c >= 'A' && c <= 'Z')
                        || (c >= 'a' && c <= 'z')
                        || (c >= '0' && c <= '9')
                        || c == '_'
                        || c == '-'
                        || c == ' ';
        return allowed ? 0 : 1;
        };

        const int NAME_BUF_SIZE = 30;
        nameBuffer[NAME_BUF_SIZE] = {};
        
        ImGui::SetNextItemWidth(winW - 56.0f);
        bool pressedEnter = ImGui::InputText(
                "##name", nameBuffer, NAME_BUF_SIZE,
                ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackCharFilter,
                nameFilter);

        ImGui::Spacing();

        const bool nameValid = nameBuffer[0] != '\0';

        if (!nameValid) ImGui::BeginDisabled();
        if (ImGui::Button("Confirm", { winW - 56.0f, 32.0f }) || (pressedEnter && nameValid))
                action = NameEntryAction::CONFIRM;
        if (!nameValid) ImGui::EndDisabled();

        ImGui::End();
        ImGui::PopStyleColor(4);
        ImGui::PopStyleVar(1);

        return action;
}

LoadMenuAction DrawLoadMenu(int W, int H,
                            const std::vector<Gameloop::PlayerSave>& saves,
                            int* selectedIndex,
                            bool* deleteRequested)
{
        LoadMenuAction action = LoadMenuAction::NONE;
        *selectedIndex  = -1;
        *deleteRequested = false;

        const float winW = 500.0f;
        const float winH = 420.0f;
        ImGui::SetNextWindowPos ({ (W - winW) * 0.5f, (H - winH) * 0.5f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ winW, winH }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 24.0f, 20.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.10f, 0.08f, 0.07f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.30f, 0.22f, 0.14f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.45f, 0.33f, 0.20f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.42f, 0.25f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Text,          { 0.94f, 0.88f, 0.78f, 1.0f });

        ImGui::Begin("##loadmenu", nullptr, flags);

        ImGui::SetWindowFontScale(1.3f);
        ImGui::Text("Load Game");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        const float footerH = 50.0f;
        ImGui::BeginChild("##savelist", { winW - 48.0f, winH - 110.0f }, true);

        if (saves.empty())
        {
                ImGui::TextDisabled("No saves found.");
        }
        else
        {
                for (int i = 0; i < (int)saves.size(); i++)
                {
                ImGui::PushID(i);

                const float deleteW  = 70.0f;
                const float spacing  = 8.0f;

                const float availW   = ImGui::GetContentRegionAvail().x;
                const float loadBtnW = availW - deleteW - spacing;

                char label[128];
                snprintf(label, sizeof(label), "Slot %d: %s in %s",
                        i + 1, saves[i].player_name.c_str(), saves[i].id_scene.c_str());

                if (ImGui::Button(label, { loadBtnW, 34.0f }))
                {
                        *selectedIndex = i;
                        action = LoadMenuAction::LOAD;
                        ImGui::PopID();
                        break;
                }

                ImGui::SameLine(0.0f, spacing);

                ImGui::PushStyleColor(ImGuiCol_Button,        { 0.55f, 0.10f, 0.10f, 1.0f });
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.72f, 0.18f, 0.18f, 1.0f });
                ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.80f, 0.25f, 0.25f, 1.0f });

                if (ImGui::Button("Delete", { deleteW, 34.0f }))
                {
                        *selectedIndex   = i;
                        *deleteRequested = true;
                        // action = LoadMenuAction::NONE; // unnecessary.. but the program breaks SOMETIMES if this isn't here?????
                        ImGui::PopStyleColor(3);
                        ImGui::PopID();
                        break;
                }

                ImGui::PopStyleColor(3);
                ImGui::PopID();

                ImGui::Spacing();
                }
        }

        ImGui::EndChild();

        ImGui::Spacing();

        if (ImGui::Button("Back", { winW - 48.0f, 32.0f }))
                action = LoadMenuAction::BACK;

        ImGui::End();
        ImGui::PopStyleColor(5);
        ImGui::PopStyleVar(1);

        return action;
}


} // display namespace