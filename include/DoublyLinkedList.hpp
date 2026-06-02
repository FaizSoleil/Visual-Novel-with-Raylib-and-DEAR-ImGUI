#ifndef DOUBLY_LINKED_LIST_HPP
#define DOUBLY_LINKED_LIST_HPP
#include <iostream>
#include <stdexcept>
#include "DoublyNode.hpp"

namespace dsa { //important concept for TS -> ownership, copying, aliasing, and probably many more idk.
    template <typename Data>
    class DoublyLinkedList
    {
    private:
        PtrDoublyNode<Data> first_;
        PtrDoublyNode<Data> last_;
    public:
        DoublyLinkedList();
        ~DoublyLinkedList();
        void setFirst(PtrDoublyNode<Data> newPtr);
        PtrDoublyNode<Data> getFirst() const;
        void setLast(PtrDoublyNode<Data> newPtr);
        PtrDoublyNode<Data> getLast() const;
        bool isEmpty() const;
        void insertFirst(Data& newData);
        void insertLast(Data& newData);
        void deleteFirst();
        Data peek() const;
        void print() const;
        //Rule of ->3/5/0 HOW would I know (At first, it only made shallow copies. Which causes an error by double deleting when the two objects referencing the same linked list goes out of scope.)
        DoublyLinkedList(const DoublyLinkedList& other); //copy constructor -> called destination object not exist yet (MyClass obj2 = obj1 or MyClass obj2(obj1))
        DoublyLinkedList& operator=(const DoublyLinkedList&);//copy assignment operator  -> invoked when destination object already exist (obj2 = obj1)
    };

    //std::runtime_error is a child class of a higher parent class.
    class DoublyLinkedListException : public std::runtime_error { //inheritance used!! WOWOWOW. This inherits from the class from stdl stdexcept (public just means every variable's acces stays the same)
    public:
        DoublyLinkedListException(const std::string& msg) // Search member initialiazation list if u want to know this syntax. 
            : std::runtime_error(msg)  //This syntax basically pass arguments to a parent constructor. Pass. Value. To Parent. From Child's Constructor.
        {} 
    };
}

#include "../src/DoublyLinkedList.tpp"

#endif