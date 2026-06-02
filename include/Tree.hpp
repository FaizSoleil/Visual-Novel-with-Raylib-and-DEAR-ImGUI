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
        const PtrTreeNode absoluteRoot_; //Do construct vector helper before constructing the Tree
        PtrTreeNode rootTraverse_;
        dsa::Stack<PtrTreeNode> stackHistory_;
        static PtrTreeNode setAbsoluteRoot(const std::vector<PtrTreeNode>& vectorHelper);
        static void destructVectorHelper(std::vector<PtrTreeNode>& vectorHelper); 
    public:
        static std::vector<PtrTreeNode> constructVectorHelper();
        Tree(const std::vector<PtrTreeNode>& vectorHelper);
        ~Tree(); //Ideally rule of three SHOULD be implemented but since we only need one instance of a tree, i'd say we don't need to.
        std::vector<PtrTreeNode> getAllNodes(PtrTreeNode& absoluteRoot);
        void goToChild(std::string& idNextScene);
        void goBackToAbsoluteRoot();
        void backTrack();
        PtrTreeNode getTreeNode() const;
    };
}

#endif