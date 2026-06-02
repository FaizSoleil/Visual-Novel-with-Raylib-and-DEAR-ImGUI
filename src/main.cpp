#include <vector>
#include <iostream>
#include "../include/user_defined_data.hpp"
#include "../include/TreeNode.hpp"
#include "../include/Stack.hpp"
#include "../include/Queue.hpp"
#include "../include/Gameloop.hpp"
#include "../include/db_operations.hpp"

int main() {
        // initialize story in case .db is broken/missing
        database::createTable_VN("assets/databases/visual_novel_DB.db");
        database::insertData_VN("assets/databases/visual_novel_DB.db");
        
        // pull from db
        std::vector<global::PlayerSave> save_file = database::getPlayerSave("assets/databases/visual_novel_DB.db");
        std::vector<dsa::PtrTreeNode> lookup_table = dsa::Tree::constructVectorHelper();

        dsa::Tree scene_tree(lookup_table);
        save_file = Gameloop::renderVisualNovel(&scene_tree, save_file);

        database::savePlayerData("assets/databases/visual_novel_DB.db", save_file);

        return 0;
}