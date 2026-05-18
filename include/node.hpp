#ifndef NODE_HPP
#define NODE_HPP

namespace dsa {
    class Node {
    public:
        int data; //placeholder int
        Node* next;
        Node* prev;

        Node(int value) {
            data = value;
            next = nullptr;
            prev = nullptr;
        }
    };
}

#endif