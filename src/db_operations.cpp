#include <iostream>
#include "sqlite3.h"
#include "../include/db_operations.hpp"


int createDatabase(const char* directory)
{
    sqlite3* DB;
    int exist = 0;

    exist = sqlite3_open(directory, &DB);

    if (exist != SQLITE_OK) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(DB) << "\n";
        sqlite3_close(DB); 
        return exist;
    }

    char* error_message;
    sqlite3_exec(DB, "PRAGMA foreign_keys = ON;", NULL, 0, &error_message);
    sqlite3_free(error_message);

    sqlite3_close(DB);
    return SQLITE_OK;
}

int createTable(const char* directory, std::string query)
{
    sqlite3* DB;

    try
    {
        int exit = 0;
        exit = sqlite3_open(directory, &DB);


        char* error_message;
        exit = sqlite3_exec(DB, query.c_str(), NULL, 0, &error_message);

        if (exit != SQLITE_OK)
        {
            std::cerr << "Error create table\n";
            sqlite3_free(error_message);
        }
        else
            std::cout << "Table created successfully\n";
        
        sqlite3_close(DB);
    }
    catch (const std::exception & e)
    {
        std::cerr << e.what();
    }

    return 0;
}

int insertData(const char* directory)
{
    sqlite3* DB;
    char* messageError;

    int exit = sqlite3_open(directory, &DB);

    std::string sql = "INSERT INTO "; // command here

    exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messageError);
    if (exit != SQLITE_OK)
    {
        std::cerr << "Error insert!\n";
        sqlite3_free(messageError);
    }
    else
    {
        std::cout << "Table created successfully!\n";
    }

    return 0;
}

// used one time to initialize tables (hopefully)
int createTableVN(const char* directory)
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