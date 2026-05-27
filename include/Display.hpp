#ifndef DISPLAY_HPP
#define DISPLAY_HPP

#include "../include/Gameloop.hpp"
#include "raylib.h"

namespace Display {

// ENUMS used by specific functions
// why is it a class, you ask? 
// i don't know...
enum class MainMenuAction { NONE, NEW_GAME, LOAD_GAME, QUIT };
enum class InGameMenuAction { NONE, SAVE, LOAD, QUIT };
enum class QuitConfirmAction { NONE, CONFIRM, CANCEL };
enum class NameEntryAction { NONE, CONFIRM };

extern Texture2D currentBg;
extern int currentLine;   // current dialogue line index within the active scene

void DrawBackground(int W, int H);
void LoadBackground(const std::string& path);

MainMenuAction DrawMainMenu(int W, int H, bool hasSave);
QuitConfirmAction DrawQuitConfirm(int W, int H);
InGameMenuAction DrawInGameMenu(int W, bool hasSave);
NameEntryAction DrawNameEntry(int W, int H, char* nameBuffer, int bufSize);

bool DrawCredits(int W, int H);

bool DrawDialogueBox(const Gameloop::Scene* scene, int W, int H, int* choiceIndexOut, bool showChoices);

}

#endif