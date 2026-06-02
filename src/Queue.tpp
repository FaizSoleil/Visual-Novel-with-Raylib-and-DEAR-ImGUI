#ifndef QUEUE_TPP //this definition can be named anything really
#define QUEUE_TPP //Also, the .tpp extension can be modify to anything u bloody want.

#ifdef __INTELLISENSE__
#include "../include/Queue.hpp"
#endif //This here so the real-time error checker stops putting red squiggles error here.
// DO NOT include "Queue.hpp" for real in this file. Circular include may happen.
namespace dsa
{
    template <typename Data>
    Queue<Data>::Queue() {
        list_.setFirst(nullptr);
        list_.setLast(nullptr);
    }
    
    template <typename Data>
    Queue<Data>::~Queue(){} //empty to prevent double free (This error is, as the error exceeds the limit of exasperatingly indiscernible, even with a debugger!!!) Like, holyyyyyyyy, exasperatingly indiscernible is a goddamn understatemnt, how the hell am I supposed to know that I had double freed this goddamned forsakened thingamabob. I HIGH KEY HATE raw pointers, no wonder C/C++ is considered to be one if if not the most unsafe language. I mean, having access to play around with raw memory is incredible but man, just use RUST/GO or smtg.
    
    template <typename Data>
    Queue<Data>::Queue(const Queue& other) {
        list_.setFirst(nullptr);
        list_.setLast(nullptr);

        PtrDoublyNode<Data> currentTemp = other.list_.getFirst();

        while(currentTemp != nullptr)
        {
            enqueue(currentTemp->getValue());
            currentTemp = currentTemp->getNext();
        }
    }

    template<typename Data>
    Queue<Data>& Queue<Data>::operator=(const Queue& other)
    {
        if (this == &other) return *this; //self assignment check

        while (!isEmpty()) //empty current queue
            dequeue();

        auto current = other.list_.getFirst();

        while (current != nullptr)
        {
            enqueue(current->getValue());
            current = current->getNext();
        }

        return *this; // this is a pointer to the current object, which is the one being assigned.
    }

    template <typename Data>
    bool Queue<Data>::isEmpty() const {
        return list_.isEmpty();
    }

    template <typename Data>
    void Queue<Data>::enqueue(Data newData) {
        list_.insertLast(newData);
    }

    template <typename Data>
    void Queue<Data>::dequeue() {
        list_.deleteFirst();
    }

    template <typename Data>
    Data Queue<Data>::peek() const {
        return list_.peek();
    }

    template <typename Data>
    void Queue<Data>::print() const {
        list_.print();
    }
}

#endif