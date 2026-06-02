#ifndef USER_DEFINED_DATA_HPP
#define USER_DEFINED_DATA_HPP

// Be careful of circular dependency!!!!!!
#include <string>
// Forward declaration to deal with circular dependency
// Change the struct as needed (Order from highest -> lowest in data size to minimize C++ struct padding)
// Not sure about heap memory (runtime allocated memory) though
namespace global {
    struct TableScene 
    {
        std::string id;
        std::string title;
        std::string imageFilepath;
    };

    struct TableLine 
    {
        std::string id;
        std::string idScene;
        std::string bodyText;
        int lineOrder;
    };
    // [0]=id, [1]=idCurrentScene, [2]=idNextScene, [3]=body_text
    struct TableChoice 
    {
        std::string id, 
        idCurrentScene, 
        idNextScene, 
        body_text;
    };

    struct TablePlayerSave
    {
        std::string id,
        player_name,
        id_scene;
    };

    using PlayerSave = TablePlayerSave;
}

namespace dsa{
    class TreeNode;

    struct Choice
    {
        global::TableChoice choice;
        dsa::TreeNode* nextScenePtr;
        
        Choice() = default;
        Choice(const global::TableChoice& c)
        : choice(c), nextScenePtr(nullptr)  
        {}
    };

    inline Choice choiceConvert (const global::TableChoice& globalChoice) {
        return dsa::Choice(globalChoice);
    }
}    

#endif