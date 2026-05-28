#ifndef NODE_HPP
#define NODE_HPP

namespace dsa {
    template <typename Data>
    class Node {
    private:
        Node* next;
        Node* prev;
        Data data;
    public:
        Node() { // default constructor
            next = nullptr;
            prev = nullptr;
        }

        void setNext(Node* ptr) {next = ptr;}
        Node* getNext() const {return next;}
        void setPrev(Node* ptr) {prev = ptr;}
        Node* getPrev() const {return prev;}
        Data getValue() const {return data;}
        void setValue(const Data value) {data = value;}
        Node* allocateNew() {Node* tempPointer = new Node; return tempPointer;}
    };
}
template <typename Data>
using Pointer = dsa::Node<Data>*;

#endif