#ifndef USER_DEFINED_DATA_HPP
#define USER_DEFINED_DATA_HPP

#include <string>
#include "Nodes.hpp"
#include "Queue.hpp"
#include "Stack.hpp"

    struct Choice {
        std::string body_text;
        SceneTreeNode* next_scene;
    };

    struct SceneTreeNode {
        std::string scene_id;
        std::string bg_image_filepath;
        dsa::Queue<std::string> dialogue_lines;
        std::vector<Choice> choices;
    };

#endif //honestly, just use pragma once. Ts old unc syntax. Unless writing for backward-compatibility, which we are not?