#ifndef STACK_HPP
#define STACK_HPP
#include "Node.hpp"

namespace dsa
{
    class Stack
    {
    private:
        Node* first;
        Node* last;
    public:
        Stack();
        ~Stack();
        bool isEmpty();
        void push(Pointer& newPtr);
        void pop();
        int peek();
        void print();
    };
}

#endif