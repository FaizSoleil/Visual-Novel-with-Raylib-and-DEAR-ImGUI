#ifndef DB_OPERATIONS_HPP
#define DB_OPERATIONS_HPP
#include <string>

// This is left like this for now. Relevant functions will be added later.

int createTable(const char* directory, std::string query);

int insertData_VN_test(const char* directory);
int createTableVN(const char* directory);

#endif