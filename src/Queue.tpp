#ifndef QUEUE_TPP
#define QUEUE_TPP

#ifdef __INTELLISENSE__
#include "../include/Queue.hpp"
#endif //This here so the real-time error checker stops putting red squiggles error here.
// DO NOT include "Queue.hpp" for real in this file. Circular include may happen.
namespace dsa
{
    template <typename Data>
    Queue<Data>::Queue() {
        first = nullptr;
        last = nullptr;
    };
    template <typename Data>
    Queue<Data>::~Queue() {
        dsa::PtrDoublyNode<Data> pCurrent = first;
        while (pCurrent != nullptr)
        {
            dsa::PtrDoublyNode<Data> nextNode = pCurrent->getNext();
            delete pCurrent;
            pCurrent = nextNode;
        }
    }

    template <typename Data>
    bool Queue<Data>::isEmpty() const {
        return (first == nullptr);
    }

    template <typename Data>
    void Queue<Data>::enqueue(Data newData) {
        dsa::PtrDoublyNode<Data> newPtr = new DoublyNode<Data>;
        newPtr->setValue(newData);

        if (isEmpty())
        {
            first = newPtr;
            last = newPtr;
        } else
        {
            last->setNext(newPtr);
            newPtr->setPrev(last);
            last = newPtr;
        }
    }

    template <typename Data>
    void Queue<Data>::dequeue() {
        if (isEmpty())
        {
            throw dsa::QueueException("dequeue() called on an empty Queue.");
        } else if (first == last) 
        {
            dsa::PtrDoublyNode<Data> pDelete = first;

            first = nullptr;
            last = nullptr;

            delete pDelete;
        } else
        {
            dsa::PtrDoublyNode<Data> pDelete = first;

            first = first->getNext();
            first->getPrev()->setNext(nullptr);
            first->setPrev(nullptr);

            delete pDelete;
        }
    }

    template <typename Data>
    Data Queue<Data>::peek() const {
        if (isEmpty()) throw dsa::QueueException("peek() called on an empty Queue.");

        return first->getValue();
    }

    template <typename Data>
    void Queue<Data>::print() const {
        if (isEmpty()) throw dsa::QueueException("print() called on an empty Queue.");

        dsa::PtrDoublyNode<Data> pTraverse = first;
        while (pTraverse != nullptr)
        {
            std::cout << pTraverse->getValue() << " ";
            
            pTraverse = pTraverse->getNext();
        }
        std::cout << std::endl;
    }

    template <typename Data>
    Queue<Data>::Queue(const Queue<Data>& other) : first(nullptr), last(nullptr)
    {
        PtrDoublyNode<Data> p_traverse = other.first;
        while (p_traverse != nullptr)
        {
            enqueue(p_traverse->getValue());
            p_traverse = p_traverse->getNext();
        }
    }

    template <typename Data>
    Queue<Data>& Queue<Data>::operator=(const Queue<Data>& other)
    {
        if (this == &other) return *this;

        while (!isEmpty()) dequeue();

        PtrDoublyNode<Data> p_traverse = other.first;
        while (p_traverse != nullptr)
        {
            enqueue(p_traverse->getValue());
            p_traverse = p_traverse->getNext();
        }

        return *this;
    }
}

#endif