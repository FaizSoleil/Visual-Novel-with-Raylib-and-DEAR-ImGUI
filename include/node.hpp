#ifndef NODE_HPP
#define NODE_HPP

namespace dsa {
    class Node {
    private:
        int data; //placeholder int
        Node* next;
        Node* prev;
    public:
    
        Node(int value = 0) { // default constructor
            data = value;
            next = nullptr;
            prev = nullptr;
        }

        void setNext(const Pointer ptr) {next = ptr;}
        Pointer getNext() const {return next;}
        void setPrev(const Pointer ptr) {prev = ptr;}
        Pointer getPrev() const {return prev;}
        int getValue() const {return data;}
        void setValue(const int value) {data = value;}
    };
}

#endif