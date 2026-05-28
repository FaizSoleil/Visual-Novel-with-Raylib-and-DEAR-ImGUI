#ifndef QUEUE_HPP
#define QUEUE_HPP
#include "Node.hpp"
#include <iostream>
#include <stdexcept>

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

    //std::runtime_error is a child class of a higher parent class.
    class QueueException : public std::runtime_error { //inheritance used!! WOWOWOW. This inherits from the class from stdl stdexcept (public just means every variable's acces stays the same)
    public:
        QueueException(const std::string& msg) // Search member initialiazation list if u want to know this syntax. 
            : std::runtime_error(msg)  //This syntax basically pass arguments to a parent constructor. Pass. Value. To Parent. From Child's Constructor.
        {} 
    };
}

#include "../src/Queue.tpp"

#endif