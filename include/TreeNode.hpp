#ifndef TREE_NODE_HPP
#define TREE_NODE_HPP
#include <vector>
#include <iostream>
#include "Queue.hpp"
#include "user_defined_data.hpp"

namespace dsa {
    class TreeNode {
        private:
        global::Scene sceneMetadata;
        dsa::Queue<global::Line> dialogueLines;
        std::vector<dsa::Choice> choicesVector;
        
        public:
        TreeNode(){};
        ~TreeNode(){};
        void setSceneID(const std::string newID);
        std::string getSceneID() const;
        void setImageFilePath(const std::string newfilepath);
        void setTitle(const std::string newTitle);
        std::string getTitle() const;
        std::string getImageFilePath() const;
        void enqueueDialogue(const global::Line newDialogue);
        void dequeueDialogue();
        global::Line getDialogueLine() const;
        void addChoice(const dsa::Choice& choice);
        void popChoice();
        void setChoiceNextScenePtr(dsa::Choice& choice, TreeNode* childNode);
    };

    template <typename Data>
    
    using PtrTreeNode = dsa::TreeNode*;
}

#endif

//!unimportantRant: holy semantic satiation, what does choice even mean again?