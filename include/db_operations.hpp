#ifndef DB_OPERATIONS_HPP
#define DB_OPERATIONS_HPP
#include <string>
#include <vector>

// ___________ Structs for selecting from database _____________
// may be subject to change later, based on the implemented data structures & algorithms
namespace Database {
        struct Scene {
            std::string id;
            std::string title;
            std::string background_image;
        };

        struct Line {
            std::string id;
            std::string id_scene; 
            int line_order;
            std::string body_text;
        };

        struct Choice {
            std::string id, 
            id_current_scene, 
            id_next_scene, 
            body_text;
        };

        std::vector<Scene> getScenes(const char* dir, std::string where = "");
        std::vector<Line> getLines(const char* dir, std::string where = "");
        std::vector<Choice> getChoice(const char* dir, std::string where = "");
        int db_count(const char* directory, std::string table, std::string where_clause = "");
}
#endif