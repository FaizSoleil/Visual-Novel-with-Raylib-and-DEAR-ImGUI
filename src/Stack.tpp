#ifndef STACK_TPP //this definition can be named anything really
#define STACK_TPP //Also, the .tpp extension can be modify to anything u bloody want.

#ifdef __INTELLISENSE__
#include "../include/Stack.hpp"
#endif //This here so the real-time error checker stops putting red squiggles error here.
// DO NOT include "Stack.hpp" for real in this file. Circular include may happen.
namespace dsa
{
    template <typename Data>
    Stack<Data>::Stack() {
        list_.setFirst(nullptr);
        list_.setLast(nullptr);
    }
    
    template <typename Data>
    Stack<Data>::~Stack() {} 

    template <typename Data>
    Stack<Data>::Stack(const Stack& other) {
        list_.setFirst(nullptr);
        list_.setLast(nullptr);

        PtrDoublyNode<Data> currentTemp = other.list_.getFirst();

        while(currentTemp != nullptr)
        {
            push(currentTemp->getValue());
            currentTemp = currentTemp->getNext();
        }
    }

    template<typename Data>
    Stack<Data>& Stack<Data>::operator=(const Stack& other)
    {
        if (this == &other) return *this; //self assignment check

        while (!isEmpty()) //empty current Stack
            pop();

        auto current = other.list_.getFirst();

        while (current != nullptr)
        {
            push(current->getValue());
            current = current->getNext();
        }

        return *this; // this is a pointer to the current object, which is the one being assigned.
    }

    template <typename Data>
    bool Stack<Data>::isEmpty() const {
        return list_.isEmpty();
    }

    template <typename Data>
    void Stack<Data>::push(Data newData) {
        list_.insertFirst(newData);
    }

    template <typename Data>
    void Stack<Data>::pop() {
        list_.deleteFirst();
    }

    template <typename Data>
    Data Stack<Data>::peek() const {
        return list_.peek();
    }

    template <typename Data>
    void Stack<Data>::print() const {
        list_.print();
    }
}

#endif