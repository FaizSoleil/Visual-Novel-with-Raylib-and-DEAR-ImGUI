#include <iostream>
#include "sqlite3.h"

using namespace std;

static int createDatabase(const char* directory);
static int createTable(const char* directory);

int main()
{
    const char* directory = "test_db/car_test.db";
    sqlite3* DB_test;

    createDatabase(directory);
    createTable(directory);

    return 0;
}

static int createDatabase(const char* directory)
{
    sqlite3* DB_test;
    int exist = 0;

    exist = sqlite3_open(directory, &DB_test);

    if (exist != SQLITE_OK) {
        cerr << "Can't open database: " << sqlite3_errmsg(DB_test) << "\n";
        sqlite3_close(DB_test);
        return exist;
    }

    sqlite3_close(DB_test);
    return SQLITE_OK;
}

static int createTable(const char* directory)
{
    sqlite3* DB_test;

    string sql = "CREATE TABLE IF NOT EXISTS car("
        "id_car INT NOT NULL PRIMARY KEY, "
        "name VARCHAR(40), "
        "engine VARCHAR(40)"
        ");";

    try
    {
        int exit = 0;
        exit = sqlite3_open(directory, &DB_test);

        char* error_message;
        exit = sqlite3_exec(DB_test, sql.c_str(), NULL, 0, &error_message);

        if (exit != SQLITE_OK)
        {
            cerr << "Error create table\n";
            sqlite3_free(error_message);
        }
        else
            cout << "Table created successfully\n";
        sqlite3_close(DB_test);
    }
    catch (const exception & e)
    {
        cerr << e.what();
    }

    return 0;
}