#ifndef TREE_HPP
#define TREE_HPP
#include "user_defined_data.hpp"
#include "db_operations.hpp"
#include "TreeNode.hpp"
#include <iostream>
#include <vector>
#include <stdexcept>

namespace dsa
{
    class Tree
    {
    private:
        TreeNode* absoluteRoot;
        //stored data
    protected:
        // static std::vector<TreeNode> constructVectorHelper();
        // static void destructVectorHelper();
    public:
        Tree(){};
    };
}

#endif