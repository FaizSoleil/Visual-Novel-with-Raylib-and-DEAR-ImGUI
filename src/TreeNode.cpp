#ifndef TREE_NODE_TPP
#define TREE_NODE_TPP

#include "../include/TreeNode.hpp"
using global::TableScene;
using global::TableLine;
using global::TableChoice;

namespace dsa 
{
    void TreeNode::setScene(const TableScene newScene) {sceneMetadata = newScene;}
    TableScene TreeNode::getScene() const {return sceneMetadata;}
    void TreeNode::setSceneID(const std::string newID) {sceneMetadata.id = newID;}
    void TreeNode::setImageFilePath(const std::string newFilepath) {sceneMetadata.imageFilepath = newFilepath;}
    void TreeNode::setTitle(const std::string newTitle) {sceneMetadata.title = newTitle;}
    std::string TreeNode::getSceneID() const {return sceneMetadata.id;}
    std::string TreeNode::getImageFilePath() const {return sceneMetadata.imageFilepath;}
    std::string TreeNode::getTitle() const {return sceneMetadata.title;}
    void TreeNode::enqueueDialogue(const TableLine newDialogue) {dialogueLines.enqueue(newDialogue);}
    void TreeNode::dequeueDialogue() {dialogueLines.dequeue();}
    TableLine TreeNode::getDialogueLine() const {return dialogueLines.peek();}
    void TreeNode::addChoice(const dsa::Choice& choice) {choicesVector.push_back(choice);}
    void TreeNode::popChoice() {choicesVector.pop_back();}
    void TreeNode::connectChoiceNextScenePtr(std::vector<TreeNode*>& vectorNodeLookupTable) 
    {
        for (auto& fromChoices: choicesVector)
        {
            for (const auto& toNodePtr: vectorNodeLookupTable)
            {
                if (fromChoices.choice.idNextScene == toNodePtr->getSceneID())
                {
                    fromChoices.nextScenePtr = toNodePtr;
                } else continue;
            }
        }
    }

    dsa::Queue<TableLine> TreeNode::getDialogueQueue() {return dialogueLines;}
    std::vector<dsa::Choice> TreeNode::getChoiceVector() {return choicesVector;}


}

#endif