#ifndef STACK_TPP
#define STACK_TPP

#ifdef __INTELLISENSE__
#include "../include/Stack.hpp"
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
        PtrDoublyNode<Data> pCurrent = first;
        while (pCurrent != nullptr)
        {
            PtrDoublyNode<Data> nextNode = pCurrent->getNext();
            delete pCurrent;
            pCurrent = nextNode;
        }
    }

    template <typename Data>
    Stack<Data>::Stack(const Stack& other) {
        first = nullptr;
        last = nullptr;

        PtrDoublyNode<Data> currentTemp = other.first;

        while(currentTemp != nullptr)
        {
            push(currentTemp->getValue());
            currentTemp = currentTemp->getNext();
        }
    }

    template<typename Data>
    Stack<Data>& Stack<Data>::operator=(const Stack& other)
    {
        if (this == &other) return *this; //self assignment check

        while (!isEmpty()) //empty current queue
            pop();

        auto current = other.first;

        while (current != nullptr)
        {
            push(current->getValue());
            current = current->getNext();
        }

        return *this; // this is a pointer to the current object, which is the one being assigned. q2 = q1. this == &q2, other == &q1
    }

    template <typename Data>
    bool Stack<Data>::isEmpty() const {
        return (first == nullptr);
    }

    template <typename Data>
    void Stack<Data>::push(Data newData) {
        PtrDoublyNode<Data> newPtr = new DoublyNode<Data>;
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
            PtrDoublyNode<Data> pDelete = first;

            first = nullptr;
            last = nullptr;

            delete pDelete;
        } else
        {
            PtrDoublyNode<Data> pDelete = first;

            first = first->getNext();
            first->getPrev()->setNext(nullptr);
            first->setPrev(nullptr);

            delete pDelete;
        }
    }

    template <typename Data>
    Data Stack<Data>::peek() const {
        if (isEmpty()) throw StackException("peek() called on an empty Stack.");
        return first->getValue();
    }

    template <typename Data>
    void Stack<Data>::print() const {
        if (isEmpty()) throw StackException("print() called on an empty Stack.");

        PtrDoublyNode<Data> pTraverse = first;
        while (pTraverse != nullptr)
        {
            std::cout << pTraverse->getValue() << " ";
            
            pTraverse = pTraverse->getNext();
        }
        std::cout << std::endl;
    }

    template <typename Data>
    Stack<Data>::Stack(const Stack<Data>& other)
    {
        first = nullptr;
        last  = nullptr;

        if (other.isEmpty())
            return;

        // walk other from top to bottom, collect into a temporary array,
        // then push in reverse so order is preserved
        std::vector<Data> temp;
        PtrDoublyNode<Data> pTraverse = other.first;
        while (pTraverse != nullptr)
        {
            temp.push_back(pTraverse->getValue());
            pTraverse = pTraverse->getNext();
        }

        for (int i = (int)temp.size() - 1; i >= 0; i--)
            push(temp[i]);
    }

    template <typename Data>
    Stack<Data>& Stack<Data>::operator=(const Stack<Data>& other)
    {
        if (this == &other)
            return *this;

        // clear existing nodes
        PtrDoublyNode<Data> pCurrent = first;
        while (pCurrent != nullptr)
        {
            PtrDoublyNode<Data> nextNode = pCurrent->getNext();
            delete pCurrent;
            pCurrent = nextNode;
        }
        first = nullptr;
        last  = nullptr;

        if (other.isEmpty())
            return *this;

        std::vector<Data> temp;
        PtrDoublyNode<Data> pTraverse = other.first;
        while (pTraverse != nullptr)
        {
            temp.push_back(pTraverse->getValue());
            pTraverse = pTraverse->getNext();
        }

        for (int i = (int)temp.size() - 1; i >= 0; i--)
            push(temp[i]);

        return *this;
    }
}

#endif