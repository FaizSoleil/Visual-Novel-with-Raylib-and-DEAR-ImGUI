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
        return first;
    }

    void Stack::push(Pointer& newPtr) {
        if (isEmpty())
        {
            first = newPtr;
            last = newPtr;
        } else
        {
            newPtr->next = first;
            first->prev = newPtr;
            first = newPtr;
        }
    }

    Pointer Stack::pop() {
        if (isEmpty())
        {
            std::cerr << "Stack sudah kosong." << std::endl; //Mungkin ganti try catch kalau niat nanti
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

    int Stack::peek() {
        return first->data;
    }

    void Stack::print() {
        Pointer pTraverse = first;
        while (pTraverse != nullptr)
        {
            std::cout << pTraverse->data << " ";
            
            pTraverse = pTraverse->next;
        }
    }
}