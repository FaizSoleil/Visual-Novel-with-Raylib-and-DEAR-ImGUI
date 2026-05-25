#include "../include/Queue.hpp"
#include <iostream>

namespace dsa
{
    Queue::Queue() {
        first = nullptr;
        last = nullptr;
    };
    Queue::~Queue() {

    };

    bool Queue::isEmpty() {
        return (first == nullptr);
    }

    void Queue::enqueue(Pointer newPtr) {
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

    void Queue::dequeue() {
        if (isEmpty())
        {
            std::cerr << "Queue sudah kosong." << std::endl; //Mungkin ganti try catch kalau niat nanti
            return;
        } else if (first == last) 
        {
            Pointer pDelete = first;

            first = nullptr;
            last = nullptr;

            delete pDelete;
        } else
        {
            Pointer pDelete = first;

            first = first->getNext();
            first->getPrev()->setNext(nullptr);
            first->setPrev(nullptr);

            delete pDelete;
        }
    }

    int Queue::peek() {
        if (isEmpty())
        {
            std::cerr << "Queue is empty" << std::endl;
            return -1;
        }

        return first->getValue();
    }

    void Queue::print() {
        if (isEmpty()) std::cerr << "Queue kosong." << std::endl;

        Pointer pTraverse = first;
        while (pTraverse != nullptr)
        {
            std::cout << pTraverse->getValue() << " ";
            
            pTraverse = pTraverse->getNext();
        }
        std::cout << std::endl;
    }
}