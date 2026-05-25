#ifndef DB_OPERATIONS_HPP
#define DB_OPERATIONS_HPP
#include <string>
#include <vector>

// This is left like this for now. Relevant functions will be added later.

int db_count(const char* directory, std::string table, std::string where_clause = "");

#endif