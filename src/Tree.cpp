#include "../include/Tree.hpp"
#include <algorithm>
using global::TableScene;
using global::TableLine;
using global::TableChoice;

namespace dsa
{
    PtrTreeNode Tree::setAbsoluteRoot(const std::vector<PtrTreeNode>& vectorHelper) {
        for (const auto& node : vectorHelper)
        {
            if (node->getSceneID() != "sc000") continue;
            return node;
        }

        std::cerr << "setAbsoluteRoot() error: should not reach this state" << std::endl;
        return nullptr;
    }

    Tree::Tree(const std::vector<PtrTreeNode>& vectorHelper) : absoluteRoot(setAbsoluteRoot(vectorHelper)) {
        std::vector<PtrTreeNode> vectorHelperConnect = vectorHelper;

        rootTraverse = absoluteRoot;
        for (const auto& node : vectorHelperConnect)
        {
            node->connectChoiceNextScenePtr(vectorHelperConnect);
        }
    }


    Tree::~Tree() {
        if (rootTraverse == nullptr) return;

        std::vector<PtrTreeNode> deleter = getAllNodes(rootTraverse);

        Tree::destructVectorHelper(deleter);
    }

    std::vector<PtrTreeNode> Tree::constructVectorHelper() {
        std::vector<PtrTreeNode> vectorHelper;
        std::vector<TableScene> databaseScenes;
        std::vector<TableLine> databaseLines;
        std::vector<TableChoice> databaseChoices;
        databaseScenes = database::getScenes("assets/databases/visual_novel_DB.db");
        databaseLines = database::getLines("assets/databases/visual_novel_DB.db");
        databaseChoices = database::getChoices("assets/databases/visual_novel_DB.db");
        
        for (const auto& databaseScene : databaseScenes) {
            std::vector<TableLine> tempVectorLines; std::vector<TableChoice> tempVectorChoices;
            PtrTreeNode ptrTreeNode = new TreeNode;
            
            ptrTreeNode->setScene(databaseScene); //Set Scene

            for (const auto& databaseLine : databaseLines) //Get lines that belongs to a specific node
            {
                if (databaseLine.id == databaseScene.id) {
                    tempVectorLines.push_back(databaseLine);
                } else continue;
            }

            std::sort(tempVectorLines.begin(), tempVectorLines.end(), [](const TableLine& a, const TableLine& b){ //sort ascending
                return a.lineOrder < b.lineOrder;
            });

            for (const auto& line : tempVectorLines)
            {
                ptrTreeNode->enqueueDialogue(line); //enqueue lines;
            }

            for (const auto& databaseChoice : databaseChoices) //Get choices that belongs to a specific node
            {
                if (databaseChoice.id == databaseScene.id) {
                    tempVectorChoices.push_back(databaseChoice);
                } else continue;
            }

            for (const auto& choice : tempVectorChoices)
            {
                Choice tempChoice = choiceConvert(choice);
                ptrTreeNode->addChoice(tempChoice); //add choice;
            }

            vectorHelper.push_back(ptrTreeNode); //add built tree node
        }

        return vectorHelper;
    }

    std::vector<PtrTreeNode> Tree::getAllNodes(PtrTreeNode& absoluteRoot) {
        if (absoluteRoot == nullptr) {
            std::cerr << "getAllNodes() absolute root is nullptr, empty vector returned";
            std::vector<PtrTreeNode> emptyVector; emptyVector.clear();
            return emptyVector;
        };

        std::vector<PtrTreeNode> vectorHelper;
        std::vector<PtrTreeNode> vectorCollector;
        
        vectorHelper.push_back(absoluteRoot);
        vectorCollector.push_back(absoluteRoot);

        while (!vectorHelper.empty())
        {
            PtrTreeNode curr = vectorHelper.back();
            std::vector<dsa::Choice> vectorChoiceHelper = curr->getChoiceVector();
            vectorHelper.pop_back();

            bool alreadyStored = 0;

            for (dsa::Choice child : vectorChoiceHelper)
            {
                if (child.nextScenePtr == nullptr) continue;

                for (PtrTreeNode storedNode : vectorCollector)
                {
                    if (child.choice.idNextScene == storedNode->getSceneID())
                    {
                        alreadyStored = 1;
                        break;
                    }
                }
                if (alreadyStored) continue;
                vectorCollector.push_back(child.nextScenePtr);
                vectorHelper.push_back(child.nextScenePtr);
            }
        }
        return vectorCollector;
    }

    void Tree::destructVectorHelper(std::vector<PtrTreeNode>& vectorHelper) {
        for (auto& node : vectorHelper)
        {
            delete node;
        }
    }

    void Tree::goToChild(std::string& targetIdNextScene){
        stackHistory.push(rootTraverse);

        for (const auto& rootChoices : rootTraverse->getChoiceVector())
        {
            if (rootChoices.choice.idNextScene == targetIdNextScene)
            {
                rootTraverse = rootChoices.nextScenePtr; 
                return;
            }
        }
    }

    void Tree::backTrack(){
        rootTraverse = stackHistory.peek();
        stackHistory.pop();
    };

    PtrTreeNode Tree::getTreeNode() const {return rootTraverse;}


    void Tree::goBackToAbsoluteRoot(){
        rootTraverse = absoluteRoot;
    }
}