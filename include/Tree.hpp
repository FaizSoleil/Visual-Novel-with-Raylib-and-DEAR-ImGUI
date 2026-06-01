#ifndef TREE_HPP
#define TREE_HPP
#include "user_defined_data.hpp"
#include "db_operations.hpp"
#include "TreeNode.hpp"
#include "Stack.hpp"
#include <iostream>
#include <vector>
#include <stdexcept>

namespace dsa
{
    class Tree
    {
    private:
        const PtrTreeNode absoluteRoot; //Do construct vector helper before constructing the Tree
        PtrTreeNode rootTraverse;
        dsa::Stack<PtrTreeNode> stackHistory;
        static PtrTreeNode setAbsoluteRoot(const std::vector<PtrTreeNode>& vectorHelper);
    public:
        static std::vector<PtrTreeNode> constructVectorHelper();
        static void destructVectorHelper(std::vector<PtrTreeNode>& vectorHelper); 
        Tree(const std::vector<PtrTreeNode>& vectorHelper);
        ~Tree();
        std::vector<PtrTreeNode> getAllNodes(PtrTreeNode& absoluteRoot);
        void goToChild(std::string& idNextScene);
        void goBackToAbsoluteRoot();
        void backTrack();
        PtrTreeNode getTreeNode() const;
    };
}

#endif