#include <string>
#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"
#include "../include/Display.hpp"
#include "../include/Gameloop.hpp"
#include "../include/user_defined_data.hpp"
#include "../include/TreeNode.hpp"
#include "../include/Stack.hpp"
#include "../include/Queue.hpp"

// don't ask me how ANY of these work --soleil
// all images by rotata from pixiv, my deepest gratitude to them, obviously will be replaced later down the line

namespace Display {
    
Texture2D current_bg = {0};

// loads background image
void LoadBackground(const std::string& path)
{
        if (current_bg.id != 0)
                UnloadTexture(current_bg);

        current_bg = LoadTexture(path.c_str());
}

// draw current_bg stretched to fill the window
// draw white background if no image
void DrawBackground(int w, int h)
{
        if (current_bg.id != 0)
                DrawTexturePro(current_bg,
                        { 0, 0, (float)current_bg.width, (float)current_bg.height },
                        { 0, 0, (float)w, (float)h },
                        { 0, 0 }, 0.0f, WHITE);
        else
            DrawRectangleGradientV(0, 0, w, h,
                    { 255, 255, 255, 255 }, { 255, 255, 255, 255 });
}

// display main menu
MainMenuAction DrawMainMenu(int w, int h, bool has_save)
{    
        MainMenuAction action = MainMenuAction::NONE;

        const float win_w = 340.0f;
        const float win_h = has_save ? 220.0f : 180.0f;
        // DrawText("INTO THE DEPTHS OF T-HOUSE", w / 15.0f, h * 0.5f - 200.0f, 70, BLACK);
        ImGui::SetNextWindowPos ({ (w - win_w) * 0.5f, (h - win_h) * 0.5f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ win_w, win_h }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize  |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 30.0f, 28.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.0f, 0.0f, 0.0f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.15f, 0.15f, 0.15f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.35f, 0.35f, 0.35f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.55f, 0.55f, 1.0f });

        ImGui::Begin("##mainmenu", nullptr, flags);

        ImGui::SetWindowFontScale(1.4f);
        // ImGui::Text("INTO THE DEPTHS OF T-HOUSE");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        const float btn_w = win_w - 60.0f;

        if (ImGui::Button("New Game", { btn_w, 36.0f }))
                action = MainMenuAction::NEW_GAME;

        if (!has_save)
        {
                ImGui::BeginDisabled();
                ImGui::Button("Load Game", { btn_w, 36.0f });
                ImGui::EndDisabled();
        }
        else
        {
                if (ImGui::Button("Load Game", { btn_w, 36.0f }))
                        action = MainMenuAction::LOAD_GAME;
        }

        if (ImGui::Button("Quit", { btn_w, 36.0f }))
                action = MainMenuAction::QUIT;

        ImGui::End();
        ImGui::PopStyleColor(4);
        ImGui::PopStyleVar(1);

        return action;
}

// display menu during main game loop
InGameMenuAction DrawInGameMenu(int w, bool has_save)
{
        InGameMenuAction action = InGameMenuAction::NONE;

        const float win_w   = 160.0f;
        const float win_h   = has_save ? 188.0f : 154.0f;
        const float margin  = 16.0f;

        ImGui::SetNextWindowPos ({ (float)w - win_w - margin, margin }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ win_w, win_h }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(0.85f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 12.0f, 12.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.0f, 0.0f, 0.0f, 0.85f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.15f, 0.15f, 0.15f, 1.0f  });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.35f, 0.35f, 0.35f, 1.0f  });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.55f, 0.55f, 1.0f  });

        ImGui::Begin("##ingamemenu", nullptr, flags);

        const float btn_w = win_w - 24.0f;

        if (ImGui::Button("Save", { btn_w, 30.0f }))
                action = InGameMenuAction::SAVE;

        if (!has_save)
        {
                ImGui::BeginDisabled();
                ImGui::Button("Load##disabled", { btn_w, 30.0f });
                ImGui::EndDisabled();
        }
        else
        {
                if (ImGui::Button("Load", { btn_w, 30.0f }))
                        action = InGameMenuAction::LOAD;
        }

        if (ImGui::Button("History", { btn_w, 30.0f }))
                action = InGameMenuAction::HISTORY;

        if (ImGui::Button("Quit", { btn_w, 30.0f }))
                action = InGameMenuAction::QUIT;

        ImGui::End();
        ImGui::PopStyleColor(4);
        ImGui::PopStyleVar(1);

        return action;
}

// quit confirm window
QuitConfirmAction DrawQuitConfirm(int w, int h)
{
        QuitConfirmAction action = QuitConfirmAction::NONE;

        const float win_w = 300.0f;
        const float win_h = 120.0f;
        ImGui::SetNextWindowPos ({ (w - win_w) * 0.5f, (h - win_h) * 0.5f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ win_w, win_h }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 24.0f, 20.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.0f, 0.0f, 0.0f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.15f, 0.15f, 0.15f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.35f, 0.35f, 0.35f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.55f, 0.55f, 1.0f });

        ImGui::Begin("##quitconfirm", nullptr, flags);

        ImGui::TextWrapped("Quit to main menu? Unsaved progress will be lost.");
        ImGui::Spacing();

        const float half_w = (win_w - 48.0f - 8.0f) * 0.5f;

        if (ImGui::Button("Yes", { half_w, 30.0f }))
                action = QuitConfirmAction::CONFIRM;

        ImGui::SameLine(0.0f, 8.0f);

        if (ImGui::Button("No", { half_w, 30.0f }))
                action = QuitConfirmAction::CANCEL;

        ImGui::End();
        ImGui::PopStyleColor(4);
        ImGui::PopStyleVar(1);

        return action;
}

// returns true when player click to return to the main menu
bool DrawCredits(int w, int h)
{

        // TODO: replace with actual credit content
        const char* line1 = "THAT\"S ALL";
        const char* line2 = "Click anywhere or press Space to return";

        int text1_w = MeasureText(line1, 40);
        int text2_w = MeasureText(line2, 20);

        DrawText(line1, (w - text1_w) / 2, h / 2 - 40, 40, BLACK);
        DrawText(line2, (w - text2_w) / 2, h / 2 + 20, 20, WHITE);

        return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_SPACE);
}

// function for typewriter effect in drawdialoguebox
void TickTypewriter(TypewriterState& tw, const std::string& full_text, float delta_time, float chars_per_sec)
{
        if (tw.finished) return;

        tw.elapsed    += delta_time;
        tw.chars_shown = (int)(tw.elapsed * chars_per_sec);

        if (tw.chars_shown >= (int)full_text.size()) {
                tw.chars_shown = (int)full_text.size();
                tw.finished    = true;
        }
}

// accursed dialogue box
bool DrawDialogueBox(const std::string& line_text,
                     const std::vector<dsa::Choice>& choices,
                     int w, int h,
                     int* choice_index_out, bool show_choices)
{
        static TypewriterState  tw;
        static std::string      last_line;

        if (line_text != last_line)
        {
                last_line = line_text;
                tw.Reset();
        }

        TickTypewriter(tw, line_text, GetFrameTime());
        const std::string visible = line_text.substr(0, tw.chars_shown);

        const float box_h = 200.0f;
        const float pad_x = 40.0f;
        const float box_y = (float)h - box_h - 20.0f;
        const float box_w = (float)w - pad_x * 2.0f;

        bool advanced      = false;
        *choice_index_out  = -1;

        ImGui::SetNextWindowPos ({ pad_x, box_y }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ box_w, box_h }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar    | ImGuiWindowFlags_NoResize     |
                ImGuiWindowFlags_NoMove        | ImGuiWindowFlags_NoScrollbar  |
                ImGuiWindowFlags_NoCollapse    | ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 28.0f, 22.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.0f, 0.0f, 0.0f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Border,        { 1.0f, 1.0f, 1.0f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.15f, 0.15f, 0.15f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.35f, 0.35f, 0.35f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.55f, 0.55f, 1.0f });

        ImGui::Begin("##dialogue", nullptr, flags);

        ImGui::PushStyleColor(ImGuiCol_Text, { 1.0f, 1.0f, 1.0f, 1.0f });
        ImGui::SetWindowFontScale(1.25f);
        ImGui::TextWrapped("%s", visible.c_str());
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleColor();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        if (show_choices && tw.finished)
        {
                for (int i = 0; i < (int)choices.size(); i++)
                {
                        if (ImGui::Button(choices[i].choice.body_text.c_str(), { box_w - 56.0f, 28.0f }))
                        {
                                *choice_index_out = i;
                                advanced = true;
                        }
                }
        }
        else if (!tw.finished)
        {
                if (ImGui::InvisibleButton("##advance", { box_w - 56.0f, 32.0f }))
                {
                        tw.chars_shown = (int)line_text.size();
                        tw.finished    = true;
                }
        }
        else
        {
                if (ImGui::InvisibleButton("##advance", { box_w - 56.0f, 32.0f }))
                        advanced = true;
        }

        ImGui::End();
        ImGui::PopStyleColor(5);
        ImGui::PopStyleVar(1);

        return advanced;
}

// 
NameEntryAction DrawNameEntry(int w, int h, char* name_buffer, int buf_size)
{
        NameEntryAction action = NameEntryAction::NONE;

        const float win_w = 360.0f;
        const float win_h = 150.0f;
        ImGui::SetNextWindowPos ({ (w - win_w) * 0.5f, (h - win_h) * 0.5f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ win_w, win_h }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 28.0f, 22.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.0f, 0.0f, 0.0f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.15f, 0.15f, 0.15f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.35f, 0.35f, 0.35f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.55f, 0.55f, 1.0f });

        ImGui::Begin("##nameentry", nullptr, flags);

        ImGui::Text("Enter your name:");
        ImGui::Spacing();

        if (ImGui::IsWindowAppearing())
                ImGui::SetKeyboardFocusHere();

        // lambda to constrain player name input
        auto name_filter = [](ImGuiInputTextCallbackData* data) -> int {
        ImWchar c = data->EventChar;
        bool allowed = (c >= 'A' && c <= 'Z')
                        || (c >= 'a' && c <= 'z')
                        || (c >= '0' && c <= '9')
                        || c == '_'
                        || c == '-'
                        || c == ' ';
        return allowed ? 0 : 1;
        };

        const int name_buf_size = 30;
        name_buffer[name_buf_size] = {};
        
        ImGui::SetNextItemWidth(win_w - 56.0f);
        bool pressed_enter = ImGui::InputText(
                "##name", name_buffer, name_buf_size,
                ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackCharFilter,
                name_filter);

        ImGui::Spacing();

        const bool name_valid = name_buffer[0] != '\0';

        if (!name_valid) ImGui::BeginDisabled();
        if (ImGui::Button("Confirm", { win_w - 56.0f, 32.0f }) || (pressed_enter && name_valid))
                action = NameEntryAction::CONFIRM;
        if (!name_valid) ImGui::EndDisabled();

        ImGui::End();
        ImGui::PopStyleColor(4);
        ImGui::PopStyleVar(1);

        return action;
}

LoadMenuAction DrawLoadMenu(int w, int h,
                            const std::vector<global::PlayerSave>& saves,
                            int* selected_index,
                            bool* delete_requested)
{
        LoadMenuAction action   = LoadMenuAction::NONE;
        *selected_index         = -1;
        *delete_requested       = false;

        const float win_w = 500.0f;
        const float win_h = 420.0f;
        ImGui::SetNextWindowPos ({ (w - win_w) * 0.5f, (h - win_h) * 0.5f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ win_w, win_h }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 24.0f, 20.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.0f, 0.0f, 0.0f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.15f, 0.15f, 0.15f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.35f, 0.35f, 0.35f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.55f, 0.55f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Text,          { 1.0f, 1.0f, 1.0f, 1.0f });

        ImGui::Begin("##loadmenu", nullptr, flags);

        ImGui::SetWindowFontScale(1.3f);
        ImGui::Text("Load Game");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        const float footer_h = 50.0f;
        ImGui::BeginChild("##savelist", { win_w - 48.0f, win_h - 110.0f }, true);

        if (saves.empty())
        {
                ImGui::TextDisabled("No saves found.");
        }
        else
        {
                for (int i = 0; i < (int)saves.size(); i++)
                {
                ImGui::PushID(i);

                const float delete_w  = 70.0f;
                const float spacing   = 8.0f;

                const float avail_w   = ImGui::GetContentRegionAvail().x;
                const float load_btn_w = avail_w - delete_w - spacing;

                char label[128];
                snprintf(label, sizeof(label), " %s in %s",
                        saves[i].player_name.c_str(), saves[i].id_scene.c_str());

                if (ImGui::Button(label, { load_btn_w, 34.0f }))
                {
                        *selected_index = i;
                        action = LoadMenuAction::LOAD;
                        ImGui::PopID();
                        break;
                }

                ImGui::SameLine(0.0f, spacing);

                ImGui::PushStyleColor(ImGuiCol_Button,        { 0.15f, 0.15f, 0.15f, 1.0f });
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.35f, 0.35f, 0.35f, 1.0f });
                ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.55f, 0.55f, 1.0f });

                if (ImGui::Button("Delete", { delete_w, 34.0f }))
                {
                        *selected_index   = i;
                        *delete_requested = true;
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

        if (ImGui::Button("Back", { win_w - 48.0f, 32.0f }))
                action = LoadMenuAction::BACK;

        ImGui::End();
        ImGui::PopStyleColor(5);
        ImGui::PopStyleVar(1);

        return action;
}

HistoryMenuAction DrawHistoryMenu(int w, int h,
                                  const dsa::Stack<std::string>& history_stack)
{
        HistoryMenuAction action = HistoryMenuAction::NONE;

        const float win_w = 500.0f;
        const float win_h = 420.0f;
        ImGui::SetNextWindowPos ({ (w - win_w) * 0.5f, (h - win_h) * 0.5f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ win_w, win_h }, ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(1.0f);

        ImGuiWindowFlags flags =
                ImGuiWindowFlags_NoTitleBar  | ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove      | ImGuiWindowFlags_NoCollapse;

        ImGui::PushStyleVar  (ImGuiStyleVar_WindowPadding,  { 24.0f, 20.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg,      { 0.0f, 0.0f, 0.0f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Button,        { 0.15f, 0.15f, 0.15f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 0.35f, 0.35f, 0.35f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  { 0.55f, 0.55f, 0.55f, 1.0f });
        ImGui::PushStyleColor(ImGuiCol_Text,          { 1.0f, 1.0f, 1.0f, 1.0f });

        ImGui::Begin("##historymenu", nullptr, flags);

        ImGui::SetWindowFontScale(1.3f);
        ImGui::Text("History");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::BeginChild("##historylist", { win_w - 48.0f, win_h - 110.0f }, true);

        if (history_stack.isEmpty())
        {
                ImGui::TextDisabled("No history yet.");
        }
        else
        {
                // iterate a copy so we don't mutate the real stack
                dsa::Stack<std::string> probe = history_stack;
                int index = 0;
                while (!probe.isEmpty())
                {
                        ImGui::PushID(index);
                        ImGui::TextWrapped("%s", probe.peek().c_str());
                        ImGui::Spacing();
                        probe.pop();
                        ImGui::PopID();
                        index++;
                }
        }

        ImGui::EndChild();

        ImGui::Spacing();

        if (ImGui::Button("Back", { win_w - 48.0f, 32.0f }))
                action = HistoryMenuAction::BACK;

        ImGui::End();
        ImGui::PopStyleColor(5);
        ImGui::PopStyleVar(1);

        return action;
}


} // display namespace