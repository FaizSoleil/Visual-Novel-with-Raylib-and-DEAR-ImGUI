#ifndef USER_DEFINED_DATA_HPP
#define USER_DEFINED_DATA_HPP

// Be careful of circular dependency!!!!!!
#include <string>
// Forward declaration to deal with circular dependency
namespace global{
    struct Scene;
    struct Line;
    struct Choice;
}
namespace dsa{
    class TreeNode;

    struct Choice
    {
        std::string id, 
        idCurrentScene, 
        idNextScene, 
        body_text;
        dsa::TreeNode* nextScenePtr;
        
        Choice(const global::Choice& c)
        : id(c.id),
        idCurrentScene(c.idCurrentScene),
        idNextScene(c.idNextScene),
        body_text(c.body_text),
        nextScenePtr(nullptr)
        {}
    };

    dsa::Choice choiceConvert (global::Choice globalChoice) {
        return dsa::Choice(globalChoice);
    }
}    

// Change the struct as needed (Order from highest -> lowest in data size to minimize C++ struct padding)
// Not sure about heap memory (runtime allocated memory) though

namespace global {
    struct Scene 
    {
        std::string id;
        std::string title;
        std::string imageFilepath;
    };

    struct Line 
    {
        std::string id;
        std::string idScene; 
        int lineOrder;
        std::string bodyText;
    };
    struct Choice 
    {
        std::string id, 
        idCurrentScene, 
        idNextScene, 
        body_text;
    };
}

#endif 