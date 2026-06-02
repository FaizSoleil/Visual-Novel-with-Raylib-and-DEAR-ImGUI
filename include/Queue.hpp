#ifndef QUEUE_HPP
#define QUEUE_HPP
#include <iostream>
#include <stdexcept>
#include "DoublyLinkedList.hpp"

namespace dsa { //important concept for TS -> ownership, copying, aliasing, and probably many more idk.
    template <typename Data>
    class Queue
    {
    private:
        DoublyLinkedList<Data> list_;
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
}

#include "../src/Queue.tpp"

#endif