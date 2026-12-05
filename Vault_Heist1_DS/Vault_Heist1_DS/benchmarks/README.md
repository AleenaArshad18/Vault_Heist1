# Data Structure Benchmarks

From a Visual Studio Developer Command Prompt, run:

    cl /O2 /std:c++20 /EHsc DataStructureBenchmarks.cpp ..\BST.cpp ..\AVLTree.cpp ..\MaxHeap.cpp /Fe:DataStructureBenchmarks.exe
    DataStructureBenchmarks.exe

The benchmark compares BST and AVL build height/time, AVL order-statistic query time, bottom-up heap construction and Heap Sort. Timings depend on CPU/compiler; record the processor, compiler, Release configuration and input seed in the report. Never compare Debug timings with Release timings.