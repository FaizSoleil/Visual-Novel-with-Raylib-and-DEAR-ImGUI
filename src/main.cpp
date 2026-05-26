#include <string>
#include <vector>
#include "../include/renderer.hpp"
#include "../include/db_operations.hpp"
#include "../include/Queue.hpp"
#include "../include/Stack.hpp"
#include "../include/Node.hpp"

// helper to print section headers
void section(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

template <typename Data>
void testStack(dsa::Stack<Data>& s, const std::vector<Data>& values) {
    // test push
    section("Stack");
    for (const Data& val : values) {
        s.push(val);
        std::cout << "Stack: " << val << "\n";
    }
    s.print();

    // test peek and pop until empty
    section("Peek and Pop");
    while (!s.isEmpty()) {
        try {
            std::cout << "Peek: " << s.peek() << "\n";
            s.pop();
            s.print();
        } catch (const dsa::StackException& error) {
            std::cerr << "Exception: " << error.what() << "\n";
            break;
        }
    }

    // test edge cases — operations on empty Stack
    section("Edge Cases (empty Stack)");
    try {
        s.peek();
    } catch (const dsa::StackException& error) {
        std::cerr << "peek() on empty: " << error.what() << "\n";
    }

    try {
        s.print();
    } catch (const dsa::StackException& error) {
        std::cerr << "print() on empty: " << error.what() << "\n";
    }

    try {
        s.pop();
    } catch (const dsa::StackException& error) {
        std::cerr << "pop() on empty: " << error.what() << "\n";
    }
}

template <typename Data>
void testQueue(dsa::Queue<Data>& q, const std::vector<Data>& values) {
    // test enqueue
    section("Enqueue");
    for (const Data& val : values) {
        q.enqueue(val);
        std::cout << "Enqueued: " << val << "\n";
    }
    q.print();

    // test peek and dequeue until empty
    section("Peek and Dequeue");
    while (!q.isEmpty()) {
        try {
            std::cout << "Peek: " << q.peek() << "\n";
            q.dequeue();
            q.print();
        } catch (const dsa::QueueException& error) {
            std::cerr << "Exception: " << error.what() << "\n";
            break;
        }
    }

    // test edge cases — operations on empty queue
    section("Edge Cases (empty queue)");
    try {
        q.peek();
    } catch (const dsa::QueueException& error) {
        std::cerr << "peek() on empty: " << error.what() << "\n";
    }

    try {
        q.print();
    } catch (const dsa::QueueException& error) {
        std::cerr << "print() on empty: " << error.what() << "\n";
    }

    try {
        q.dequeue();
    } catch (const dsa::QueueException& error) {
        std::cerr << "dequeue() on empty: " << error.what() << "\n";
    }
}

int main() {
    // test int
    section("Queue<int>");
    dsa::Queue<int> queueInt;
    testQueue(queueInt, {1, 2, 3});

    // test string
    section("Queue<string>");
    dsa::Queue<std::string> queueStr;
    testQueue(queueStr, {"Hello,", "Beautiful template,", "No errors!"});

    // test double
    section("Queue<double>");
    dsa::Queue<double> queueDouble;
    testQueue(queueDouble, {1.1, 2.2, 3.3});

    section("Stack<int>");
    dsa::Stack<int> StackInt;
    testStack(StackInt, {1, 2, 3});

    // test string
    section("Stack<string>");
    dsa::Stack<std::string> stackStr;
    testStack(stackStr, {"Hello,", "Beautiful template,", "No errors!"});

    // test double
    section("Stack<double>");
    dsa::Stack<double> stackDouble;
    testStack(stackDouble, {1.1, 2.2, 3.3});

    std::cout << "\nAll tests completed.\n";
    return 0;
}

    // struct Choice {
    //     std::string body_text;
    //     SceneTreeNode* next_scene;
    // }
    // struct SceneTreeNode {
    //     std::string scene_id;
    //     std::string bg_image_filepath;
    //     dsa::Queue dialogue_libes;
    //     std::vector<Choice> choices;
    // };