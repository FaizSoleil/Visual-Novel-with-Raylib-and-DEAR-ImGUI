#ifndef DB_OPERATIONS_HPP
#define DB_OPERATIONS_HPP

// This is left like this for now. Relevant functions will be added later.

int createTable(const char* directory, std::string query);
int insertData(const char* directory, std::string query);
int createTableVN(const char* directory);

#endif