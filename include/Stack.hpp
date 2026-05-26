#ifndef STACK_HPP
#define STACK_HPP
#include "Node.hpp"
#include <iostream>
#include <stdexcept>

namespace dsa
{
    template <typename Data>
    class Stack
    {
    private:
        Node<Data>* first;
        Node<Data>* last;
    public:
        Stack();
        ~Stack();
        bool isEmpty();
        void push(Data newData);
        void pop();
        Data peek();
        void print();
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