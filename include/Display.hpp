#ifndef DISPLAY_HPP
#define DISPLAY_HPP

#include "raylib.h"
#include "../include/Gameloop.hpp"
#include "../include/user_defined_data.hpp"

namespace Display {

enum class MainMenuAction   { NONE, NEW_GAME, LOAD_GAME, QUIT };
enum class InGameMenuAction { NONE, SAVE, LOAD, HISTORY, QUIT };
enum class NameEntryAction  { NONE, CONFIRM };
enum class LoadMenuAction   { NONE, LOAD, BACK };
enum class QuitConfirmAction{ NONE, CONFIRM, CANCEL };
enum class HistoryMenuAction{ NONE, BACK };

extern Texture2D current_bg;

void DrawBackground(int w, int h);
void LoadBackground(const std::string& path);

MainMenuAction    DrawMainMenu   (int w, int h, bool has_save);
QuitConfirmAction DrawQuitConfirm(int w, int h);
InGameMenuAction  DrawInGameMenu (int w, bool has_save);
NameEntryAction   DrawNameEntry  (int w, int h, char* name_buffer, int buf_size);

bool DrawCredits(int w, int h);

bool DrawDialogueBox(const std::string& line_text,
                     const std::vector<dsa::Choice>& choices,
                     int w, int h,
                     int* choice_index_out, bool show_choices);

LoadMenuAction DrawLoadMenu(int w, int h,
                            const std::vector<global::PlayerSave>& saves,
                            int* selected_index, bool* delete_requested);

HistoryMenuAction DrawHistoryMenu(int w, int h,
                                  const dsa::Stack<std::string>& history_stack);

// // for typewriter effect in dialgoue box
struct TypewriterState {
        float elapsed     = 0.0f;
        int   chars_shown = 0;
        bool  finished    = false;

        void Reset() { elapsed = 0.0f; chars_shown = 0; finished = false; }
};

void TickTypewriter(TypewriterState& tw, const std::string& full_text, float delta_time, float chars_per_sec = 50.0f);

}

#endif