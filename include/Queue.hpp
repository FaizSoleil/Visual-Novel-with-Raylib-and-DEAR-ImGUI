#ifndef QUEUE_HPP
#define QUEUE_HPP
#include "Node.hpp"

namespace dsa
{
    class Queue
    {
    private:
        Node* first;
        Node* last;
    public:
        Queue();
        ~Queue();
        bool isEmpty();
        void enqueue(Pointer& newPtr);
        Pointer dequeue();
        int peek();
        void print();
    };

    using Pointer = Node*;
}

#endif