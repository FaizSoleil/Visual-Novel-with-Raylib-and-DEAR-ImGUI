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
        } catch (const dsa::QueueException& e) {
            std::cerr << "Exception: " << e.what() << "\n";
            break;
        }
    }

    // test edge cases — operations on empty queue
    section("Edge Cases (empty queue)");
    try {
        q.peek();
    } catch (const dsa::QueueException& e) {
        std::cerr << "peek() on empty: " << e.what() << "\n";
    }

    try {
        q.dequeue();
    } catch (const dsa::QueueException& e) {
        std::cerr << "dequeue() on empty: " << e.what() << "\n";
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