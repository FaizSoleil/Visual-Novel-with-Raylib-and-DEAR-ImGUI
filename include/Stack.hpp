#ifndef STACK_HPP
#define STACK_HPP
#include <iostream>
#include <stdexcept>
#include "DoublyNode.hpp"

namespace dsa
{
    template <typename Data>
    class Stack
    {
    private:
        PtrDoublyNode<Data> first;
        PtrDoublyNode<Data> last;
    public:
        Stack();
        ~Stack();
        bool isEmpty() const;
        void push(Data newData);
        void pop();
        Data peek() const;
        void print() const;
        Stack(const Stack& other); //copy constructor         
        Stack& operator=(const Stack&);//copy assignment operator
    };

    class StackException : public std::runtime_error {
    public:
        StackException(const std::string& msg)
            : std::runtime_error(msg)
        {}
    };
}

#include "../src/Stack.tpp"

#endif