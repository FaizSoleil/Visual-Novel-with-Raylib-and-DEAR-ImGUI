#ifndef DB_OPERATIONS_HPP
#define DB_OPERATIONS_HPP
#include <string>
#include <vector>

// ideally should contain only one function
// but who knows what this will transform into

int renderVisualNovel(
                      const std::vector<std::vector<std::string>>& scenes, 
                      const std::vector<std::string>& backgrounds
                     );

#endif