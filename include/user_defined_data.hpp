#ifndef USER_DEFINED_DATA_HPP
#define USER_DEFINED_DATA_HPP

// Be careful of circular dependency!!!!!!
#include <string>

// Forward declaration to deal with circular dependency
namespace dsa{
    class Tree;
}    

// Change the struct as needed (Order from highest -> lowest in data size to minimize C++ struct padding)
// Not sure about heap memory (runtime allocated memory) though

    struct Scene 
    {
            std::string id;
            std::string title;
            std::string background_image;
    };

    struct Line 
    {
            std::string id;
            std::string id_scene; 
            int line_order;
            std::string body_text;
    };
    struct Choice 
    {
        std::string id, 
            id_current_scene, 
            id_next_scene, 
            body_text;
    };

#endif 