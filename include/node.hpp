#ifndef NODE_HPP
#define NODE_HPP

namespace dsa {
    class Node {
    private:
        Node* next;
        Node* prev;
    public:
        int data; //placeholder int
        Node(int value = 0) { // default constructor
            data = value;
            next = nullptr;
            prev = nullptr;
        }

        void setNext(Node* ptr) {next = ptr;}
        Node* getNext() const {return next;}
        void setPrev(Node* ptr) {prev = ptr;}
        Node* getPrev() const {return prev;}
        int getValue() const {return data;}
        void setValue(const int value) {data = value;}
        Node* allocateNew() {Node* tempPointer = new dsa::Node; return tempPointer;}
    };
}

using Pointer = dsa::Node*;

#endif