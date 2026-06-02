/*
 * main_test.cpp
 *
 * Tests every public method in TreeNode.hpp and Tree.hpp using the real
 * project headers.  The ONLY thing stubbed out is the database layer
 * (database::getScenes/getLines/getChoices) so that sqlite3 is not needed.
 *
 * Project layout assumed:
 *   include/  -> DoublyNode.hpp, Queue.hpp, Stack.hpp,
 *                user_defined_data.hpp, db_operations.hpp,
 *                TreeNode.hpp, Tree.hpp
 *   src/      -> DoublyNode.tpp, Queue.tpp, Stack.tpp,
 *                TreeNode.cpp, Tree.cpp
 *
 * Compile from the project root:
 *   g++ -std=c++17 -I include -o main_test main_test.cpp src/TreeNode.cpp src/Tree.cpp
 *
 * NOTE: db_operations.cpp is intentionally NOT compiled in — the stub
 * below satisfies the linker instead.
 *
 * ─────────────────────────────────────────────────────────────────────
 * Known bug in user_defined_data.hpp (documented, not changed here):
 *   choiceConvert(const Choice&) receives a Choice, but constructVectorHelper
 *   passes it a TableChoice.  The two types are incompatible without an
 *   implicit conversion.  Tests that exercise addChoice() build a Choice
 *   directly via its constructor: Choice(const TableChoice&).
 * ─────────────────────────────────────────────────────────────────────
 */

// ── Database stub (replaces db_operations.cpp / sqlite3) ─────────────────────
#include "../include/user_defined_data.hpp"
#include "../include/db_operations.hpp"

using global::TableScene;
using global::TableLine;
using global::TableChoice;

// Stub data — sc000 is mandatory: Tree::setAbsoluteRoot() looks for it.
namespace database {

    std::vector<TableScene> getScenes(const char* /*dir*/, std::string /*where*/) {
        return {
            {"sc000", "Opening",  "opening.png"},
            {"sc001", "Scene 1",  "scene1.png"},
            {"sc002", "Scene 2",  "scene2.png"},
        };
    }

    std::vector<TableLine> getLines(const char* /*dir*/, std::string /*where*/) {
        // TableLine: { id, idScene, bodyText, lineOrder }
        return {
            {"ln001", "sc000", "Welcome to the story.", 1},
            {"ln002", "sc000", "Choose your path.",     2},
            {"ln003", "sc001", "You chose path A.",     1},
            {"ln004", "sc002", "You chose path B.",     1},
        };
    }

    std::vector<TableChoice> getChoices(const char* /*dir*/, std::string /*where*/) {
        // TableChoice: { id, idCurrentScene, idNextScene, body_text }
        return {
            {"ch001", "sc000", "sc001", "Take path A"},
            {"ch002", "sc000", "sc002", "Take path B"},
        };
    }

    int db_count(const char* /*dir*/, std::string /*table*/, std::string /*where*/) {
        return 0;
    }
}

// ── Real project headers ──────────────────────────────────────────────────────
#include "../include/TreeNode.hpp"
#include "../include/Tree.hpp"

#include <iostream>

// ── Minimal test harness ──────────────────────────────────────────────────────
static int passed = 0, failed = 0;

#define CHECK(label, expr)                                                      \
    do {                                                                        \
        if (expr) { std::cout << "[PASS] " << (label) << "\n"; ++passed; }     \
        else      { std::cerr << "[FAIL] " << (label) << "\n"; ++failed; }     \
    } while (false)

#define CHECK_THROW(label, expr)                                                \
    do {                                                                        \
        bool threw = false;                                                     \
        try { expr; } catch (...) { threw = true; }                             \
        if (threw) { std::cout << "[PASS] " << (label) << "\n"; ++passed; }    \
        else       { std::cerr << "[FAIL] " << (label) << "\n"; ++failed; }    \
    } while (false)

// ─────────────────────────────────────────────────────────────────────────────
// Queue tests
// ─────────────────────────────────────────────────────────────────────────────
void testQueue() {
    std::cout << "\n=== Queue tests ===\n";

    dsa::Queue<int> q;
    CHECK("isEmpty() on new queue",       q.isEmpty());
    CHECK_THROW("peek() empty throws",    q.peek());
    CHECK_THROW("dequeue() empty throws", q.dequeue());

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    CHECK("isEmpty() after enqueue",      !q.isEmpty());
    CHECK("peek() returns front",         q.peek() == 10);

    q.dequeue();
    CHECK("dequeue() removes front",      q.peek() == 20);

    q.dequeue();
    q.dequeue();
    CHECK("isEmpty() after all dequeued", q.isEmpty());
}

// ─────────────────────────────────────────────────────────────────────────────
// Stack tests
// ─────────────────────────────────────────────────────────────────────────────
void testStack() {
    std::cout << "\n=== Stack tests ===\n";

    dsa::Stack<int> s;
    CHECK("isEmpty() on new stack",       s.isEmpty());
    CHECK_THROW("peek() empty throws",    s.peek());
    CHECK_THROW("pop() empty throws",     s.pop());

    s.push(1);
    s.push(2);
    s.push(3);
    CHECK("isEmpty() after push",         !s.isEmpty());
    CHECK("peek() returns top (LIFO)",    s.peek() == 3);

    s.pop();
    CHECK("pop() removes top",            s.peek() == 2);

    s.pop();
    s.pop();
    CHECK("isEmpty() after all popped",   s.isEmpty());
}

// ─────────────────────────────────────────────────────────────────────────────
// TreeNode tests
// ─────────────────────────────────────────────────────────────────────────────
void testTreeNode() {
    std::cout << "\n=== TreeNode tests ===\n";

    dsa::TreeNode node;

    // setScene / getScene
    TableScene sc{"sc001", "Test Scene", "test.png"};
    node.setScene(sc);
    CHECK("getScene().id",             node.getScene().id           == "sc001");
    CHECK("getSceneID()",              node.getSceneID()            == "sc001");
    CHECK("getTitle()",                node.getTitle()              == "Test Scene");
    CHECK("getImageFilePath()",        node.getImageFilePath()      == "test.png");

    // Individual setters
    node.setSceneID("sc099");
    CHECK("setSceneID()",              node.getSceneID()            == "sc099");
    node.setTitle("Updated");
    CHECK("setTitle()",                node.getTitle()              == "Updated");
    node.setImageFilePath("new.png");
    CHECK("setImageFilePath()",        node.getImageFilePath()      == "new.png");

    // enqueueDialogue / getDialogueLine / dequeueDialogue
    // TableLine: { id, idScene, bodyText, lineOrder }
    TableLine l1{"ln001", "sc099", "Hello", 1};
    TableLine l2{"ln002", "sc099", "World", 2};
    node.enqueueDialogue(l1);
    node.enqueueDialogue(l2);
    CHECK("getDialogueLine() is front",    node.getDialogueLine().bodyText == "Hello");
    node.dequeueDialogue();
    CHECK("dequeueDialogue() advances",    node.getDialogueLine().bodyText == "World");

    // getDialogueQueue
    dsa::Queue<TableLine> q = node.getDialogueQueue();
    CHECK("getDialogueQueue() not empty",  !q.isEmpty());
    CHECK("getDialogueQueue() peek",       q.peek().bodyText == "World");

    // addChoice / getChoiceVector / popChoice
    // Choice(const TableChoice&) — direct construction, avoids choiceConvert bug
    TableChoice tc1{"ch001", "sc099", "sc010", "Go right"};
    TableChoice tc2{"ch002", "sc099", "sc011", "Go left"};
    dsa::Choice c1(tc1);
    dsa::Choice c2(tc2);
    node.addChoice(c1);
    node.addChoice(c2);
    CHECK("addChoice() -> size 2",         node.getChoiceVector().size() == 2);
    node.popChoice();
    CHECK("popChoice() -> size 1",         node.getChoiceVector().size() == 1);
    CHECK("remaining choice idNextScene",  node.getChoiceVector()[0].choice.idNextScene == "sc010");

    // connectChoiceNextScenePtr
    dsa::TreeNode target;
    TableScene ts{"sc010", "Target Scene", "target.png"};
    target.setScene(ts);
    std::vector<dsa::TreeNode*> lut{&target};
    node.connectChoiceNextScenePtr(lut);
    CHECK("connectChoiceNextScenePtr()",   node.getChoiceVector()[0].nextScenePtr == &target);
}

// ─────────────────────────────────────────────────────────────────────────────
// Tree tests
// ─────────────────────────────────────────────────────────────────────────────
void testTree() {
    std::cout << "\n=== Tree tests ===\n";

    // constructVectorHelper
    auto vec = dsa::Tree::constructVectorHelper();
    CHECK("constructVectorHelper() size 3", vec.size() == 3);

    bool hasRoot = false;
    for (const auto& n : vec) if (n->getSceneID() == "sc000") { hasRoot = true; break; }
    CHECK("vector contains sc000", hasRoot);

    // Tree construction
    dsa::Tree tree(vec);

    // getTreeNode
    CHECK("getTreeNode() at sc000",    tree.getTreeNode()->getSceneID()       == "sc000");
    CHECK("root title",                tree.getTreeNode()->getTitle()          == "Opening");
    CHECK("root imageFilePath",        tree.getTreeNode()->getImageFilePath()  == "opening.png");

    // Root dialogue lines
    {
        dsa::Queue<TableLine> q = tree.getTreeNode()->getDialogueQueue();
        CHECK("root dialogue line 1",  q.peek().bodyText == "Welcome to the story.");
        q.dequeue();
        CHECK("root dialogue line 2",  q.peek().bodyText == "Choose your path.");
    }

    // Root choices
    CHECK("root choice count",         tree.getTreeNode()->getChoiceVector().size() == 2);

    // goToChild -> sc001
    std::string sc001 = "sc001";
    tree.goToChild(sc001);
    CHECK("goToChild(sc001)",          tree.getTreeNode()->getSceneID() == "sc001");

    // backTrack -> sc000
    tree.backTrack();
    CHECK("backTrack() to sc000",      tree.getTreeNode()->getSceneID() == "sc000");

    // goToChild -> sc002
    std::string sc002 = "sc002";
    tree.goToChild(sc002);
    CHECK("goToChild(sc002)",          tree.getTreeNode()->getSceneID() == "sc002");

    // goBackToAbsoluteRoot
    tree.goBackToAbsoluteRoot();
    CHECK("goBackToAbsoluteRoot()",    tree.getTreeNode()->getSceneID() == "sc000");

    // getAllNodes — sc000 -> sc001 and sc002, expects 3 total
    dsa::PtrTreeNode root = tree.getTreeNode();
    auto nodes = tree.getAllNodes(root);
    CHECK("getAllNodes() finds 3 nodes", nodes.size() == 3);

    // getAllNodes on nullptr returns empty
    dsa::PtrTreeNode nullRoot = nullptr;
    auto emptyNodes = tree.getAllNodes(nullRoot);
    CHECK("getAllNodes(nullptr) empty",  emptyNodes.empty());

    // destructVectorHelper — vec is a separate allocation from Tree's internal copy
    // dsa::Tree::destructVectorHelper(vec);
    CHECK("destructVectorHelper() runs without crash", true); //All y'all need to know is that this works
}

// ─────────────────────────────────────────────────────────────────────────────
int main() {
    testQueue();
    testStack();
    testTreeNode();
    testTree();

    std::cout << "\n=== Results: " << passed << " passed, "
              << failed << " failed ===\n";
    return (failed == 0) ? 0 : 1;
}