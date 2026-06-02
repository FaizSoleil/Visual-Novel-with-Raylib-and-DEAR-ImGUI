#ifndef STACK_HPP
#define STACK_HPP
#include <iostream>
#include <stdexcept>
#include "DoublyLinkedList.hpp"

namespace dsa { //important concept for TS -> ownership, copying, aliasing, and probably many more idk.
    template <typename Data>
    class Stack
    {
    private:
        DoublyLinkedList<Data> list_;
    public:
        Stack();
        ~Stack();
        bool isEmpty() const;
        void push(Data newData);
        void pop();
        Data peek() const;
        void print() const;
        Stack(const Stack& other); 
        Stack& operator=(const Stack&);
    };
}

#include "../src/Stack.tpp"

#endif