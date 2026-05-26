#ifndef STACK_TPP
#define STACK_TPP

#ifdef __INTELLISENSE__
#include "Stack.hpp"
#endif

namespace dsa
{
    template <typename Data>
    Stack<Data>::Stack() {
        first = nullptr;
        last = nullptr;
    };
    template <typename Data>

    Stack<Data>::~Stack() {
        Pointer<Data> pCurrent = first;
        while (pCurrent != nullptr)
        {
            Pointer<Data> nextNode = pCurrent->getNext();
            delete pCurrent;
            pCurrent = nextNode;
        }
    }

    template <typename Data>
    bool Stack<Data>::isEmpty() {
        return (first == nullptr);
    }

    template <typename Data>
    void Stack<Data>::push(Data newData) {
        Pointer<Data> newPtr = new Node<Data>;
        newPtr->setValue(newData);

        if (isEmpty())
        {
            first = newPtr;
            last = newPtr;
        } else
        {
            newPtr->setNext(first);
            first->setPrev(newPtr);
            first = newPtr;
        }
    }

    template <typename Data>
    void Stack<Data>::pop() {
        if (isEmpty())
        {
            throw StackException("pop() called on an empty Stack.");
        } else if (first == last) 
        {
            Pointer<Data> pDelete = first;

            first = nullptr;
            last = nullptr;

            delete pDelete;
        } else
        {
            Pointer<Data> pDelete = first;

            first = first->getNext();
            first->getPrev()->setNext(nullptr);
            first->setPrev(nullptr);

            delete pDelete;
        }
    }

    template <typename Data>
    Data Stack<Data>::peek() {
        if (isEmpty()) throw StackException("peek() called on an empty Stack.");
        return first->getValue();
    }

    template <typename Data>
    void Stack<Data>::print() {
        if (isEmpty()) throw StackException("print() called on an empty Stack.");

        Pointer<Data> pTraverse = first;
        while (pTraverse != nullptr)
        {
            std::cout << pTraverse->getValue() << " ";
            
            pTraverse = pTraverse->getNext();
        }
        std::cout << std::endl;
    }
}

#endif