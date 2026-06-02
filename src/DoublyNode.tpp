#ifndef DOUBLY_NODE_TPP
#define DOUBLY_NODE_TPP

#include "../include/DoublyNode.hpp"

namespace dsa 
{
    //DoublyNode
    template <typename Data>
    void DoublyNode<Data>::setNext(DoublyNode* ptr) {next_ = ptr;}

    template <typename Data>
    DoublyNode<Data>* DoublyNode<Data>::getNext() const {return next_;}

    template <typename Data>
    void DoublyNode<Data>::setPrev(DoublyNode<Data>* ptr) {prev_ = ptr;}

    template <typename Data>
    DoublyNode<Data>* DoublyNode<Data>::getPrev() {return prev_;}

    template <typename Data>
    Data DoublyNode<Data>::getValue() const {return data_;}

    template <typename Data>
    void DoublyNode<Data>::setValue(const Data value) {data_ = value;}

    template <typename Data>
    DoublyNode<Data>* DoublyNode<Data>::allocateNew() {DoublyNode<Data>* tempPointer = new DoublyNode<Data>; return tempPointer;}
}

#endif