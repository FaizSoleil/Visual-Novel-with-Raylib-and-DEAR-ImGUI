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
            last->next = newPtr;
            newPtr->prev = last;
            last = newPtr;
        }
    }

    Pointer Queue::dequeue() {
        if (isEmpty())
        {
            std::cerr << "Queue sudah kosong." << std::endl; //Mungkin ganti try catch kalau niat nanti
            return nullptr;
        } else if (first == last) 
        {
            Pointer hasil = first;

            first = nullptr;
            last = nullptr;

            return hasil;
        } else
        {
            Pointer hasil = first;

            first = first->next;
            first = first->prev->next = nullptr;
            first->prev = nullptr;

            return hasil;
        }
    }

    int Queue::peek() {
        return first->data;
    }

    void Queue::print() {
        Pointer pTraverse = first;
        while (pTraverse != nullptr)
        {
            std::cout << pTraverse->data << " ";
            
            pTraverse = pTraverse->next;
        }
    }
}