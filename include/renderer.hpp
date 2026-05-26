#ifndef RENDERER_HPP
#define RENDERER_HPP
#include <string>
#include <vector>

// these structs are ONLY for when the data structures have finished being built from the database, used EXCLUSIVELY for rendering
// as the data structures portion of the game has yet to be finished, these are very much subject to change
namespace Renderer {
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

        // ideally should contain only one function
        // but who knows what this will transform into

        int renderVisualNovel(
                            const std::vector<std::vector<std::string>>& scenes, 
                            const std::vector<std::string>& backgrounds
                            );
}
#endif