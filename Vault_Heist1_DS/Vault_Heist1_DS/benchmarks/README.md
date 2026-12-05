# Data Structure Benchmarks

Run from a Visual Studio Developer Command Prompt in the project directory:

```bat
cl /O2 /std:c++20 /EHsc benchmarks\DataStructureBenchmarks.cpp BST.cpp AVLTree.cpp MaxHeap.cpp /Fe:DataStructureBenchmarks.exe
DataStructureBenchmarks.exe
```

The benchmark compares sorted insertion into BST and AVL (height and elapsed time), repeated AVL kth-smallest queries, bottom-up heap construction, and Heap Sort.

Use Release or `/O2`, not Debug, for timing comparisons. Record CPU, compiler version, build mode and input size with results. Timings vary by machine and are not correctness tests.
