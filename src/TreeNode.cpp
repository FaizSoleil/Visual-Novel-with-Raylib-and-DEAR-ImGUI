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
    void TreeNode::setChoiceNextScenePtr(dsa::Choice& choice, TreeNode* childNode) {choice.nextScenePtr = childNode;}
}

#endif