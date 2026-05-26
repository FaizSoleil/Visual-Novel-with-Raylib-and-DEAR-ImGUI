#ifndef QUEUE_HPP
#define QUEUE_HPP
#include "Node.hpp"
#include <iostream>

namespace dsa
{
    template <typename Data>
    class Queue
    {
    private:
        Node<Data>* first;
        Node<Data>* last;
    public:
        Queue();
        ~Queue();
        bool isEmpty();
        void enqueue(Data newData);
        void dequeue();
        Data peek();
        void print();
    };
}

#include "../src/Queue.tpp"

#endif