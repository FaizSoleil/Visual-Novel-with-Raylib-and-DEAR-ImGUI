#ifndef DB_OPERATIONS_HPP
#define DB_OPERATIONS_HPP
#include <string>
#include <vector>
#include "user_defined_data.hpp"

// ___________ Structs for selecting from database _____________
// may be subject to change later, based on the implemented data structures & algorithms
using global::TableScene;
using global::TableLine;
using global::TableChoice;
using global::TablePlayerSave;

namespace database {
    std::vector<TableScene>      getScenes(const char* dir, std::string where = "");
    std::vector<TableLine>       getLines(const char* dir, std::string where = "");
    std::vector<TableChoice>     getChoices(const char* dir, std::string where = "");
    std::vector<TablePlayerSave> getPlayerSave(const char* dir, std::string where = "");
    int db_count(const char* directory, std::string table, std::string where_clause = "");

    int insertData_VN(const char* directory);
    int createTable_VN(const char* directory);
    int savePlayerData(const char* dir, const std::vector<TablePlayerSave>& saves);
    int updatePlayerSave(const char* dir, const global::TablePlayerSave& save);
}

#endif