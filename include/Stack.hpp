#ifndef QUEUE_HPP
#define QUEUE_HPP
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
        Pointer pop();
        int peek();
        void print();
    };

    using Pointer = Node*;
}

#endif