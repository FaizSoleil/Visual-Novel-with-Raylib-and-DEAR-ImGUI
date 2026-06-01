#include <vector>
#include <iostream>
#include "../include/user_defined_data.hpp"
#include "../include/TreeNode.hpp"
#include "../include/Stack.hpp"
#include "../include/Queue.hpp"
#include "../include/Gameloop.hpp"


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


    std::vector<Gameloop::PlayerSave> save_file;

    Gameloop::Scene TheWings;
    TheWings.id_scene        = "ending_a";
    TheWings.background_image = "assets/img/test_3.png";
    TheWings.line_scene      = {
        "Have you ever seen a stuffed genius?",
        "I am happy. At a time like this, even love is pleasant."
    };

    Gameloop::Scene Metamorphosis;
    Metamorphosis.id_scene         = "ending_b";
    Metamorphosis.background_image = "assets/img/test_3.png";
    Metamorphosis.line_scene       = {
        "As GREGOR SAMSA awoke one morning from uneasy dream he found himself transformed in his bed into a gigantic insect.",
        "He was lying on his hard, as it were armor-plated, back."
    };

    Gameloop::Scene scene2;
    scene2.id_scene         = "scene_2";
    scene2.background_image = "assets/img/test_2.png";
    scene2.line_scene       = {
        "I caught the two o'clock bus. It was very hot.",
        "I ate at the restaurant, at Celeste's, as usual.",
        "Everybody felt very sorry for me.",
        "Celeste said, \"You only have one mother.\"",
        "Hwell..."
    };
    scene2.choices = {
        { "The Wings",  &TheWings },
        { "Metamorphosis", &Metamorphosis }
    };


    Gameloop::Scene scene1;
    scene1.id_scene         = "scene_1";
    scene1.background_image = "assets/img/test_1.png";
    scene1.line_scene       = {
        "Maman died today. Or yesterday maybe, I don't know.",
        "I got a telegram from the home: \"Mother deceased. Funeral tomorrow. Faithfully yours.\"",
        "That doesn't mean anything. Maybe it was yesterday.",
        "The old people's home is at Marengo, about eighty kilometers from Algiers.",
        "I'll take the two o'clock bus and get there in the afternoon.",
    };
    scene1.choices = { { "...", &scene2 } };

    save_file = Gameloop::renderVisualNovel(&scene1, save_file);

    return 0;
}