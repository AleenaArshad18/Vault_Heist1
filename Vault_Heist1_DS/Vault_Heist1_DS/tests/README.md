# Model Unit Tests

From a Visual Studio Developer Command Prompt, run:

    cl /std:c++20 /EHsc DataStructureTests.cpp ..\BinaryTree.cpp ..\BST.cpp ..\AVLTree.cpp ..\MaxHeap.cpp /Fe:DataStructureTests.exe
    DataStructureTests.exe

The standalone model tests check Binary Tree traversal and reconstruction, BST deletion and queries, AVL balance and order statistics, and Max Heap insertion, extraction and sorting. A successful run prints ALL MODEL TESTS PASSED.