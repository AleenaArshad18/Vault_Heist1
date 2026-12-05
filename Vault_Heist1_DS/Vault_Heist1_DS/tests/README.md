# Model and Level Data Tests

Run these commands from the repository's project directory (the folder containing `levels/`):

```bat
cl /nologo /std:c++20 /EHsc tests\DataStructureTests.cpp BinaryTree.cpp BST.cpp AVLTree.cpp MaxHeap.cpp LevelRepository.cpp SeededRandom.cpp /Fe:DataStructureTests.exe
DataStructureTests.exe
```

The test program checks Binary Tree traversals, reconstruction, height and diameter; BST search and deletion; AVL rotations and order statistics; Max Heap construction, extraction and sorting; deterministic random sequences; and all 20 JSON level definitions.

The JSON checks use relative paths, so run the executable with the project directory as its working directory.
