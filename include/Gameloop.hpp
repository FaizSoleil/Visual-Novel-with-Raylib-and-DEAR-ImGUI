#ifndef RENDERER_HPP
#define RENDERER_HPP
#include <string>
#include <vector>
#include "../include/Tree.hpp"

namespace Gameloop {

std::vector<global::PlayerSave> renderVisualNovel(dsa::Tree* scene_tree, std::vector<global::PlayerSave> player_save);

}

#endif