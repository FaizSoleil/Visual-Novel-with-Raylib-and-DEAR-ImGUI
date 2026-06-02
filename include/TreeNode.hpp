#ifndef TREE_NODE_HPP
#define TREE_NODE_HPP
#include <vector>
#include <iostream>
#include "Queue.hpp"
#include "user_defined_data.hpp"

using global::TableScene;
using global::TableLine;
using global::TableChoice;

namespace dsa {
    class TreeNode {
        private:
        TableScene sceneMetadata_;
        dsa::Queue<TableLine> dialogueLines_;
        std::vector<dsa::Choice> choicesVector_;
        
        public:
        TreeNode(){};
        ~TreeNode();
        void setScene(const TableScene newScene);
        TableScene getScene() const;
        void setSceneID(const std::string newID);
        std::string getSceneID() const;
        void setImageFilePath(const std::string newfilepath);
        void setTitle(const std::string newTitle);
        std::string getTitle() const;
        std::string getImageFilePath() const;
        void enqueueDialogue(const TableLine newDialogue);
        void dequeueDialogue();
        dsa::Queue<TableLine> getDialogueQueue();
        TableLine getDialogueLine() const;
        std::vector<dsa::Choice> getChoiceVector();
        void addChoice(const dsa::Choice& choice);
        void popChoice();
        void connectChoiceNextScenePtr(std::vector<TreeNode*>& vectorNodeLookupTable);
    };

    using PtrTreeNode = dsa::TreeNode*;
}

#endif

//!unimportantRant: holy semantic satiation, what does choice even mean again?