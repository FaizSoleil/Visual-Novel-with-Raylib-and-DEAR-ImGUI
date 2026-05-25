#include "../include/Stack.hpp"
#include <iostream>

namespace dsa
{
    Stack::Stack() {
        first = nullptr;
        last = nullptr;
    };
    Stack::~Stack() {

    };

    bool Stack::isEmpty() {
        return first == nullptr;
    }

    void Stack::push(Pointer& newPtr) {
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

    void Stack::pop() {
        if (isEmpty())
        {
            std::cerr << "Stack sudah kosong." << std::endl; //Mungkin ganti try catch kalau niat nanti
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

    int Stack::peek() {
        return first->getValue();
    }

    void Stack::print() {
        if (isEmpty()) std::cerr << "Stack kosong." << std::endl;

        Pointer pTraverse = first;
        while (pTraverse != nullptr)
        {
            std::cout << pTraverse->getValue() << " ";
            
            pTraverse = pTraverse->getNext();
        }
        std::cout << std::endl;
    }
}