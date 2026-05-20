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
        return first;
    }

    void Queue::enqueue(Pointer& newPtr) {
        if (isEmpty())
        {
            first = newPtr;
            last = newPtr;
        } else
        {
            last->setNext(newPtr);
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

            first->getNext()->setPrev(nullptr);
            first->setNext(nullptr);

            delete pDelete;
        }
    }

    int Queue::peek() {
        return first->getValue();
    }

    void Queue::print() {
        Pointer pTraverse = first;
        while (pTraverse != nullptr)
        {
            std::cout << pTraverse->getValue() << " ";
            
            pTraverse->setNext(pTraverse->getNext());
        }
    }
}