#ifndef QUEUE_HPP
#define QUEUE_HPP
#include <iostream>
#include <stdexcept>
#include "DoublyNode.hpp"

namespace dsa {
    template <typename Data>
    class Queue
    {
    private:
        PtrDoublyNode<Data> first;
        PtrDoublyNode<Data> last;
    public:
        Queue();
        ~Queue();
        bool isEmpty() const;
        void enqueue(Data newData);
        void dequeue();
        Data peek() const;
        void print() const;
        Queue(const Queue<Data>& other);
        Queue<Data>& operator=(const Queue<Data>& other);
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