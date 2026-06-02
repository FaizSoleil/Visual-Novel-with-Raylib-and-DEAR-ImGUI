#ifndef DOUBLY_NODE_HPP
#define DOUBLY_NODE_HPP
#include <vector>
#include <iostream> 
#include "user_defined_data.hpp"

namespace dsa {
    template <typename Data>
    class DoublyNode {
    private:
        DoublyNode* next_;
        DoublyNode* prev_;
        Data data_;
    public:
        DoublyNode() : next_(nullptr), prev_(nullptr) {} // default constructor and sets next & prev before the constructor runs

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

#include "../src/DoublyNode.tpp"

#endif

//!unimportantRant: holy semantic satiation, what does choice even mean again?