#pragma once

int createDatabase(const char* directory);
int createTable(const char* directory, std::string query);
int insertData(const char* directory);
int createTableVN(const char* directory);