#ifndef DOUBLY_NODE_HPP
#define DOUBLY_NODE_HPP
#include <vector>
#include <iostream> 
#include "user_defined_data.hpp"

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

    template <typename Data>
    using PtrDoublyNode = dsa::DoublyNode<Data>*;   
}

#endif

//!unimportantRant: holy semantic satiation, what does choice even mean again?