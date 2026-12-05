#include "../BST.h"
#include "../AVLTree.h"
#include "../MaxHeap.h"
#include <chrono>
#include <iostream>
#include <cstdlib>

static int height(Node* n){if(!n)return 0;int a=height(n->left),b=height(n->right);return 1+(a>b?a:b);}
int main()
{
    const int n=5000;
    auto start=std::chrono::high_resolution_clock::now();
    BST bst;
    for(int i=0;i<n;++i) bst.insert(i);
    auto mid=std::chrono::high_resolution_clock::now();
    AVLTree avl;
    for(int i=0;i<n;++i) avl.insert(i);
    auto end=std::chrono::high_resolution_clock::now();
    auto bstMs=std::chrono::duration_cast<std::chrono::milliseconds>(mid-start).count();
    auto avlMs=std::chrono::duration_cast<std::chrono::milliseconds>(end-mid).count();
    std::cout<<"Sorted insertion n="<<n<<std::endl;
    std::cout<<"BST height="<<height(bst.getRoot())<<" build_ms="<<bstMs<<std::endl;
    std::cout<<"AVL height="<<avl.getHeight()<<" build_ms="<<avlMs<<std::endl;

    auto qStart=std::chrono::high_resolution_clock::now();
    long long checksum=0;
    for(int i=1;i<=100000;++i) checksum+=avl.kth((i%n)+1);
    auto qEnd=std::chrono::high_resolution_clock::now();
    std::cout<<"100000 AVL kth queries ms="
        <<std::chrono::duration_cast<std::chrono::milliseconds>(qEnd-qStart).count()
        <<" checksum="<<checksum<<std::endl;

    int* input=new int[n];
    for(int i=0;i<n;++i) input[i]=(i*7919)%100003;
    MaxHeap heap(n);
    heap.loadArray(input,n);
    auto hStart=std::chrono::high_resolution_clock::now();
    heap.buildMaxHeap();
    auto hEnd=std::chrono::high_resolution_clock::now();
    std::cout<<"Bottom-up heap build ms="
        <<std::chrono::duration_cast<std::chrono::milliseconds>(hEnd-hStart).count()<<std::endl;
    auto sStart=std::chrono::high_resolution_clock::now();
    heap.heapSort();
    auto sEnd=std::chrono::high_resolution_clock::now();
    std::cout<<"Heap Sort ms="
        <<std::chrono::duration_cast<std::chrono::milliseconds>(sEnd-sStart).count()<<std::endl;
    delete[] input;
    return 0;
}