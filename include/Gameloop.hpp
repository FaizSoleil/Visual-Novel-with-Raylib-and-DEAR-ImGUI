#ifndef RENDERER_HPP
#define RENDERER_HPP
#include <string>
#include <vector>
#include "../include/Tree.hpp"

namespace Gameloop {

struct PlayerSave
{
    std::string player_name;
    std::string id_scene;        
};

std::vector<PlayerSave> renderVisualNovel(dsa::Tree* scene_tree, std::vector<PlayerSave> player_save);

}

#endif