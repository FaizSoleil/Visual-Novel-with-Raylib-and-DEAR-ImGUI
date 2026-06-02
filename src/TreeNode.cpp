#include "../include/TreeNode.hpp"
using global::TableScene;
using global::TableLine;
using global::TableChoice;

namespace dsa 
{
    TreeNode::~TreeNode() {
    }
    void TreeNode::setScene(const TableScene newScene) {sceneMetadata_ = newScene;}
    TableScene TreeNode::getScene() const {return sceneMetadata_;}
    void TreeNode::setSceneID(const std::string newID) {sceneMetadata_.id = newID;}
    void TreeNode::setImageFilePath(const std::string newFilepath) {sceneMetadata_.imageFilepath = newFilepath;}
    void TreeNode::setTitle(const std::string newTitle) {sceneMetadata_.title = newTitle;}
    std::string TreeNode::getSceneID() const {return sceneMetadata_.id;}
    std::string TreeNode::getImageFilePath() const {return sceneMetadata_.imageFilepath;}
    std::string TreeNode::getTitle() const {return sceneMetadata_.title;}
    void TreeNode::enqueueDialogue(const TableLine newDialogue) {dialogueLines_.enqueue(newDialogue);}
    void TreeNode::dequeueDialogue() {dialogueLines_.dequeue();}
    TableLine TreeNode::getDialogueLine() const {return dialogueLines_.peek();}
    void TreeNode::addChoice(const dsa::Choice& choice) {choicesVector_.push_back(choice);}
    void TreeNode::popChoice() {choicesVector_.pop_back();}
    void TreeNode::connectChoiceNextScenePtr(std::vector<TreeNode*>& vectorNodeLookupTable) 
    {
        for (auto& fromChoices: choicesVector_)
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

    dsa::Queue<TableLine> TreeNode::getDialogueQueue() {return dialogueLines_;}
    std::vector<dsa::Choice> TreeNode::getChoiceVector() {return choicesVector_;}
}