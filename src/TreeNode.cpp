#ifndef TREE_NODE_TPP
#define TREE_NODE_TPP

#include "../include/TreeNode.hpp"

namespace dsa 
{
    //DoublyNode
    template <typename Data>
    void DoublyNode<Data>::setNext(DoublyNode* ptr) {next = ptr;}

    template <typename Data>
    DoublyNode<Data>* DoublyNode<Data>::getNext() const {return next;}

    template <typename Data>
    void DoublyNode<Data>::setPrev(DoublyNode<Data>* ptr) {prev = ptr;}

    template <typename Data>
    DoublyNode<Data>* DoublyNode<Data>::getPrev() {return prev;}

    template <typename Data>
    Data DoublyNode<Data>::getValue() const {return data;}

    template <typename Data>
    void DoublyNode<Data>::setValue(const Data value) {data = value;}

    template <typename Data>
    DoublyNode<Data>* DoublyNode<Data>::allocateNew() {DoublyNode<Data>* tempPointer = new DoublyNode<Data>; return tempPointer;}


    //TreeNode
}

#endif