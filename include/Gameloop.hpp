#ifndef RENDERER_HPP
#define RENDERER_HPP
#include <string>
#include <vector>

namespace Gameloop {

// these structs are ONLY for when the data structures have finished being built from the database, used EXCLUSIVELY for rendering
// as the data structures portion of the game has yet to be finished, these are very much subject to change
using DialogueLines = std::string; 

struct Choice;

struct Scene
{
    std::string id_scene;                       // for loading save files, will be used as key on searches
    std::string background_image;
    std::vector<DialogueLines> line_scene;      // to be changed to queue
    std::vector<Choice> choices;                // holds child of scenes
};

struct Choice
{
    std::string body_text;
    Scene* next_scene;
};

struct PlayerSave
{
    std::string player_name;
    std::string id_scene;        
};

std::vector<PlayerSave> renderVisualNovel(Scene* rootScene, std::vector<PlayerSave> player_save);

// bool IsLastLine(const Scene* scene, int currentLine);
// bool SceneHasChoices(const Scene* scene);


}

#endif