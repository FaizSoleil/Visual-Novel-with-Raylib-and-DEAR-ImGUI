#include <iostream>
#include "sqlite3.h"
#include "../include/db_operations.hpp"



// get all scenes from database and return it in the form
// of vector of Scene, which is a struct ver. of database

using global::TableScene;
using global::TableLine;
using global::TableChoice;
using global::TablePlayerSave;

namespace database {

static std::vector<std::vector<std::string>> db_select(const char* directory, std::string table, std::string columns, std::string where_clause = "");

std::vector<TableScene> database::getScenes(const char* dir, std::string where) 
{
    auto rows = db_select(dir, "Scene", "*");
    std::vector<TableScene> out;
    for (auto& r : rows)
        out.push_back({r[0], r[1], r[2]});
    return out;
}

// same thing as getScenes but for Lines
std::vector<TableLine> getLines(const char* dir, std::string where )
{
    auto rows = db_select(dir, "Line", "*");
    std::vector<TableLine> out;
    for (auto& r : rows)
        out.push_back({r[0], r[1], r[3], std::stoi(r[2])}); // immediately convert string to int for line_order column
    return out;
}

// same thing as getChoice but for Choices
std::vector<TableChoice> getChoices(const char* dir, std::string where)
{
    auto rows = db_select(dir, "Choice", "*");
    std::vector<TableChoice> out;
    for (auto& r : rows)
        out.push_back({r[0], r[1], r[2], r[3]});
    return out;
}

std::vector<TablePlayerSave> getPlayerSave(const char* dir, std::string where)
{
    auto rows = db_select(dir, "PlayerSave", "*");
    std::vector<TablePlayerSave> out;
    for (auto& r : rows)
        out.push_back({r[0], r[1], r[2]});
    return out;
}


static int openDatabase(const char* directory, sqlite3** DB);
// Return amount of rows in a table. where_clause parameter can be left empty to select all rows. 
// where_clause should follow SQL format eg. SELECT * FROM table WHERE [[id < 3]] <-- this is where_clause
int db_count(const char* directory, std::string table, std::string where_clause /* = "" */)
{
    sqlite3* DB;
    char* messageError = nullptr;
    int count = -1; 

    std::string query = "SELECT COUNT(*) FROM " + table;
    if (!where_clause.empty())
        query += " WHERE " + where_clause;
    query += ";";

    if (openDatabase(directory, &DB) != SQLITE_OK)
        return -1;

    // Lambda syntax is defined by sqlite, we just follow their whims
    // void* data is a pointer to our count variable, 
    // while char** values is the result that we get from query executed by sqlite3_exec
    auto callback = [](void* data, int, char** values, char**) -> int {
        if (values[0])
            *static_cast<int*>(data) = std::stoi(values[0]);
        return 0;
    };

    int status = sqlite3_exec(DB, query.c_str(), callback, &count, &messageError);
    if (status != SQLITE_OK)
    {
        std::cerr << "Error count: " << (messageError ? messageError : "unknown") << "\n";
        sqlite3_free(messageError);
    }

    sqlite3_close(DB);
    return count;
}

// Open a connection to a database, if it doesn't exist, create it. Activates foreign key for the database.
// Call this everywhere that affects DB. 
static int openDatabase(const char* directory, sqlite3** DB)   
{
    int status = sqlite3_open(directory, DB);

    if (status != SQLITE_OK) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(*DB) << "\n";
        return status;
    }

    char* error_message = nullptr;
    sqlite3_exec(*DB, "PRAGMA foreign_keys = ON;", NULL, 0, &error_message);
    sqlite3_free(error_message);

    return SQLITE_OK;
}

// it seems that the alternative method, binding that is, would be preferred.
// since we let our players insert a player name, a weirdly formatted name might break queries
// but that's tomorrow's problem, I wanna sleep
// i think it's still worth knowing, the sqlite3_exec method

// create table
// ideally only need to be called once for .db initialization
static int createTable(const char* directory, std::string query)
{
    sqlite3* DB;
    char* messageError = nullptr;
    
    if (openDatabase(directory, &DB) != SQLITE_OK)
        return -1;

    int status = sqlite3_exec(DB, query.c_str(), NULL, 0, &messageError);
    if (status != SQLITE_OK)
    {
        std::cerr << "Error insert!\n";
        sqlite3_free(messageError);
    }
    else
        std::cout << "Inserted row successfully!\n";

    sqlite3_close(DB);
    return 0;
}

// SELECT * FROM Table, return rows in form of
// vector of vectors of strings
static std::vector<std::vector<std::string>> db_select(
    const char* directory,
    std::string table,
    std::string columns,
    std::string where_clause
    )
{
    sqlite3* DB;
    sqlite3_stmt* stmt = nullptr;
    std::vector<std::vector<std::string>> results;

    std::string query = "SELECT " + columns + " FROM " + table;
    if (!where_clause.empty())
        query += " WHERE " + where_clause;
    query += ";";

    if (openDatabase(directory, &DB) != SQLITE_OK)
        return results;

    if (sqlite3_prepare_v2(DB, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Error prepare select: " << sqlite3_errmsg(DB) << "\n";
        sqlite3_close(DB);
        return results;
    }

    int col_count = sqlite3_column_count(stmt);

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        std::vector<std::string> row;
        for (int i = 0; i < col_count; i++)
        {
            // sqlite3_column_text returns NULL for SQL NULL values
            const unsigned char* val = sqlite3_column_text(stmt, i);
            row.push_back(val ? reinterpret_cast<const char*>(val) : "");
        }
        results.push_back(row);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(DB);
    return results;
}

// for inserting data into specified table
// format of 'values' param is eg. "('id001', 'scene_forest', 3)"
static int insertData(const char* directory, std::string table, std::string values)
{
    sqlite3* DB;
    sqlite3_stmt* stmt = nullptr;

    std::string query = "INSERT INTO " + table + " VALUES " + values + ";";

    if (openDatabase(directory, &DB) != SQLITE_OK)
        return -1;

    if (sqlite3_prepare_v2(DB, query.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Error prepare: " << sqlite3_errmsg(DB) << "\n";
        sqlite3_close(DB);
        return -1;
    }

    int status = sqlite3_step(stmt);
    if (status != SQLITE_DONE)
        std::cerr << "Error insert: " << sqlite3_errmsg(DB) << "\n";
    else
        std::cout << "Inserted into " << table << " successfully!\n";

    sqlite3_finalize(stmt);
    sqlite3_close(DB);
    
    return status == SQLITE_DONE ? 0 : -1;
}

// Delete all rows in a table
// SQLite3 has no truncate query, so this is the equivalent
static int db_truncate(const char* directory, std::string table)
{
    sqlite3* DB;
    char* messageError = nullptr;

    if (openDatabase(directory, &DB) != SQLITE_OK)
        return -1;

    std::string query = "DELETE FROM " + table + ";";
    int status = sqlite3_exec(DB, query.c_str(), NULL, 0, &messageError);
    if (status != SQLITE_OK)
    {
        std::cerr << "Error truncate: " << (messageError ? messageError : "unknown") << "\n";
        sqlite3_free(messageError);
        sqlite3_close(DB);
        return -1;
    }

    std::string reset = "DELETE FROM sqlite_sequence WHERE name='" + table + "';";
    sqlite3_exec(DB, reset.c_str(), NULL, 0, nullptr);

    std::cout << "Table " << table << " truncated.\n";
    sqlite3_close(DB);
    return 0;
}

// used one time to initialize test tables
static int insertData_VN_test(const char* directory)
{
    std::string insert_scene_test, insert_line_test, insert_choice_test;
    
    // truncate all tables for every insert, so there's no need to delete .db file every time
    db_truncate(directory, "Scene");
    db_truncate(directory, "Line");
    db_truncate(directory, "Choice");

    insert_scene_test = "('scn001', 'scene_test_1', '../assets/img/test_1.png'),"
                        "('scn002', 'scene_test_2', '../assets/img/test_2.png'),"
                        "('scn003', 'scene_test_3', '../assets/img/test_3.png')";

    insert_line_test = "('ln001', 'scn001', 1, 'Maman died today. Or maybe it was yesterday.'),"
                       "('ln002', 'scn001', 2, 'I got a telegram from home: Mother deceased. Funeral tomorrow. Faithfully yours.'),"
                       "('ln003', 'scn001', 3, 'That doesn''t, mean anything. Maybe it was yesterday.'),"
                       "('ln004', 'scn002', 1, 'Have you ever seen a stuffed genius?'),"
                       "('ln005', 'scn002', 2, 'I am happy. At a time like this, even love is pleasant.'),"
                       "('ln006', 'scn003', 1, 'As GREGOR SAMSA awoke one morning from uneasy dream he found himself transformed in his bed into a gigantic insect.'),"
                       "('ln007', 'scn003', 2, 'He was lying on his hard, as it were armor-plated, back.')";
    
    insert_choice_test = "('chc001', 'scn001', 'scn002', 'The Wings'),"
                         "('chc002', 'scn001', 'scn003', 'Metamorphosis')";

    insertData(directory, "Scene", insert_scene_test);
    insertData(directory, "Line", insert_line_test);
    insertData(directory, "Choice", insert_choice_test);
    return 0;
}

// used one time to initialize tables (hopefully)
static int createTable_VN(const char* directory)
{
    std::string create_player, create_scene, create_line, create_save, create_choice;

    create_player = "CREATE TABLE IF NOT EXISTS Player("
                    "id_player VARCHAR(8) NOT NULL PRIMARY KEY,"
                    "name VARCHAR(30),"
                    "created_at DATETIME);";

    create_scene  = "CREATE TABLE IF NOT EXISTS Scene("
                    "id_scene VARCHAR(8) NOT NULL PRIMARY KEY,"
                    "title VARCHAR(30),"
                    "background_image TEXT);";

    create_line   = "CREATE TABLE IF NOT EXISTS Line("
                    "id_line VARCHAR(8) NOT NULL PRIMARY KEY,"
                    "id_scene VARCHAR(8),"
                    "line_order INT(4),"
                    "body_text TEXT ,"
                    "FOREIGN KEY (id_scene) REFERENCES Scene(id_scene));";

    create_save   = "CREATE TABLE IF NOT EXISTS Player_Save("
                    "id_save VARCHAR(8) NOT NULL PRIMARY KEY,"
                    "id_player VARCHAR(8),"
                    "id_scene VARCHAR(8),"
                    "created_at DATETIME,"
                    "FOREIGN KEY (id_player) REFERENCES Player(id_player),"
                    "FOREIGN KEY (id_scene) REFERENCES Scene(id_scene));";
                    
    create_choice = "CREATE TABLE IF NOT EXISTS Choice("
                    "id_choice VARCHAR(8) NOT NULL PRIMARY KEY,"
                    "id_current_scene VARCHAR(8),"
                    "id_next_scene VARCHAR(8) ,"
                    "body_text TEXT,"
                    "FOREIGN KEY (id_current_scene) REFERENCES Scene(id_scene),"
                    "FOREIGN KEY (id_next_scene) REFERENCES Scene(id_scene));";

    createTable(directory, create_player);
    createTable(directory, create_scene);
    createTable(directory, create_line);
    createTable(directory, create_save);
    createTable(directory, create_choice);

    return 0;
}

} // namespace database