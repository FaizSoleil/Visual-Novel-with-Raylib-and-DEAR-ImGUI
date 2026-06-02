#ifndef QUEUE_HPP
#define QUEUE_HPP
#include <iostream>
#include <stdexcept>
#include "DoublyNode.hpp"

namespace dsa { //important concept for TS -> ownership, copying, aliasing, and probably many more idk.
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
        //Rule of ->3/5/0 HOW would I know (At first, it only made shallow copies. Which causes an error by double deleting when the two objects referencing the same linked list goes out of scope.)
        Queue(const Queue& other); //copy constructor -> called destination object not exist yet (MyClass obj2 = obj1 or MyClass obj2(obj1))
        Queue& operator=(const Queue&);//copy assignment operator  -> invoked when destination object already exist (obj2 = obj1)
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