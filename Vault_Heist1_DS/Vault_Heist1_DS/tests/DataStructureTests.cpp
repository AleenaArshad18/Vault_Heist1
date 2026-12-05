#include "../BinaryTree.h"
#include "../BST.h"
#include "../AVLTree.h"
#include "../MaxHeap.h"
#include "../LevelRepository.h"
#include "../SeededRandom.h"
#include <cassert>
#include <iostream>

static void testBinaryTree()
{
    BinaryTree tree;
    int pre[] = { 1, 2, 4, 5, 3 };
    int in[] = { 4, 2, 5, 1, 3 };
    tree.buildFromPreorderInorder(pre, in, 5);
    int recursive[16] = {}, iterative[16] = {};
    int recursiveCount = 0, iterativeCount = 0;
    tree.preorderRecursive(recursive, recursiveCount);
    tree.preorderIterative(iterative, iterativeCount, 16);
    assert(recursiveCount == 5 && iterativeCount == 5);
    for (int i = 0; i < recursiveCount; ++i) assert(recursive[i] == iterative[i]);
    tree.inorderRecursive(recursive, recursiveCount);
    assert(recursiveCount == 5 && recursive[0] == 4 && recursive[4] == 3);
    assert(tree.height() == 3 && tree.diameter() == 4);

    assert(tree.LCA(4, 5) == 2);
    int pathToFour[8] = {}, pathLength = 0;
    assert(tree.pathTo(4, pathToFour, pathLength));
    assert(pathLength == 3);
    assert(pathToFour[0] == 1 && pathToFour[1] == 2 && pathToFour[2] == 4);

    const int postorderForMirror[] = { 4, 5, 2, 3, 1 };
    for (int i = 0; i < 5; ++i)
        assert(tree.mirrorNode(postorderForMirror[i]));

    tree.preorderRecursive(recursive, recursiveCount);
    const int expectedMirroredPreorder[] = { 1, 3, 2, 5, 4 };
    assert(recursiveCount == 5);
    for (int i = 0; i < 5; ++i)
        assert(recursive[i] == expectedMirroredPreorder[i]);
    assert(!tree.isSymmetric());
}

static void testBST()
{
    BST tree;
    int values[] = { 50, 30, 70, 20, 40, 60, 80 };
    for (int value : values) tree.insert(value);
    int path[16] = {}, length = 0;
    assert(tree.search(40, path, &length));
    assert(!tree.search(999, path, &length));
    assert(tree.deleteValue(20));
    assert(tree.deleteValue(30));
    assert(tree.deleteValue(50));
    assert(!tree.deleteValue(999));
    int minimum = 0, maximum = 0;
    assert(tree.findMinimum(&minimum) && minimum == 40);
    assert(tree.findMaximum(&maximum) && maximum == 80);
    tree.clear();
}

static void testAVL()
{
    const int cases[4][3] = {
        { 30, 20, 10 }, { 10, 20, 30 },
        { 30, 10, 20 }, { 10, 30, 20 }
    };
    for (int c = 0; c < 4; ++c)
    {
        AVLTree tree;
        for (int i = 0; i < 3; ++i) tree.insert(cases[c][i]);
        assert(tree.isBalanced() && tree.getRoot()->data == 20);
        assert(tree.kth(1) == 10 && tree.kth(2) == 20 && tree.kth(3) == 30);
        assert(tree.rank(20) == 2 && tree.countInRange(10, 20) == 2);
        tree.remove(20);
        assert(tree.isBalanced());
    }
}

static void testHeap()
{
    MaxHeap heap(2);
    int values[] = { 3, 1, 9, 7, 2, 8 };
    heap.loadArray(values, 6);
    heap.buildMaxHeap();
    assert(heap.isMaxHeap());
    int maximum = -1;
    assert(heap.extractMax(&maximum) && maximum == 9 && heap.isMaxHeap());
    heap.loadArray(values, 6);
    heap.heapSort();
    int expected[] = { 1, 2, 3, 7, 8, 9 };
    for (int i = 0; i < 6; ++i)
    {
        int actual = -1;
        assert(heap.getValueAt(i, &actual) && actual == expected[i]);
    }
}

static void testSeededRandom()
{
    SeededRandom first(123456u), second(123456u);
    for (int i = 0; i < 100; ++i)
        assert(first.nextInt(1, 100000) == second.nextInt(1, 100000));
}

static void testAllLevelDefinitions()
{
    LevelRepository repository;
    for (int act = 1; act <= 4; ++act)
        for (int level = 1; level <= 5; ++level)
        {
            LevelDefinition definition;
            assert(repository.load(act, level, definition));
            assert(definition.act == act && definition.level == level);
            assert(definition.seed != 0 && !definition.title.empty());
            assert(!definition.description.empty());
            assert(definition.initialCount > 0 && definition.initialCount <= 32);
            assert(definition.secondaryCount <= 32);
        }
    LevelDefinition invalid;
    assert(!repository.load(0, 1, invalid));
    assert(!repository.load(5, 1, invalid));
    assert(!repository.load(1, 6, invalid));
}

int main()
{
    testBinaryTree();
    testBST();
    testAVL();
    testHeap();
    testSeededRandom();
    testAllLevelDefinitions();
    std::cout << "ALL MODEL AND LEVEL DATA TESTS PASSED" << std::endl;
    return 0;
}
