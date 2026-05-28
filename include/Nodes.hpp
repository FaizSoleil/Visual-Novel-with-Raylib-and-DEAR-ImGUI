#ifndef NODES_HPP
#define NODES_HPP
#include <vector>
#include <iostream>
#include "user_defined_data.hpp"
#include "../include/Queue.hpp"

namespace dsa {
    template <typename Data>
    class Queue;

    template <typename Data>
    class DoublyNode {
    private:
        DoublyNode* next;
        DoublyNode* prev;
        Data data;
    public:
        DoublyNode() : next(nullptr), prev(nullptr) {} // default constructor and sets next & prev before the constructor runs

        void setNext(DoublyNode* ptr);
        DoublyNode* getNext() const;
        void setPrev(DoublyNode* ptr);
        DoublyNode* getPrev();
        Data getValue() const;
        void setValue(const Data value);
        DoublyNode* allocateNew();

    };

    class TreeNode {
        private:
        std::string sceneID;
        std::string bgImgFilepath;
        dsa::Queue<std::string> dialogueLines;
        std::vector<Choice> choicesVector;
        
        public:
        TreeNode(){};
        ~TreeNode(){};
        void setSceneID(const std::string newID);
        std::string getSceneID() const;
        void setImageFilePath(const std::string newfilepath);
        std::string getImageFilePath();
        void addDialogueQueue(const std::string newDialogue);
        void dequeueDialogue(); 
        std::string getDialogueQueue() const; 
        void addChoice();
        void popChoice(); 
        //to-be-implemented
        void setChoiceNextScenePtr(std::string idCurrentScene, std::string idNextScene);

        //Implementation
        void setSceneID(const std::string newID) {sceneID = newID;};
        std::string getSceneID() const {return sceneID;}
        void setImageFilePath(const std::string newfilepath) {bgImgFilepath = newfilepath;}
        std::string getImageFilePath() const {return bgImgFilepath;}
        void enqueueDialogue(const std::string newDialogue) {dialogueLines.enqueue(newDialogue);}
        void dequeueDialogue() 
        {
            if (dialogueLines.isEmpty()) std::cerr << "dequeue() called on an empty queue." << std::endl; return; 
            dialogueLines.dequeue();
        }
        std::string getDialogueQueue() const 
        {
            if (dialogueLines.isEmpty()) std::cerr << "peek() called on an empty queue." << std::endl; return ""; 
            return dialogueLines.peek();
        }
        void addChoice(Choice choice) //could just use "move semantics"->(whatever this lingo means) to essentially "ctrl+x" but idk the syntax
        {
            choicesVector.push_back(choice);
        }
        void popChoice() 
        {
            if (choicesVector.size() == 0) std::cerr << "pop() called on an empty queue." << std::endl; return;
            choicesVector.pop_back();
        }
    };

    template <typename Data>
    using PtrDoublyNode = dsa::DoublyNode<Data>*;
}

#endif

//!unimportantRant: holy semantic satiation, what does choice even mean again?