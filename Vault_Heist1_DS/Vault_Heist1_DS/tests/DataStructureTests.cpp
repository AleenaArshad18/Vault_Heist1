#include "../BinaryTree.h"
#include "../BST.h"
#include "../AVLTree.h"
#include "../MaxHeap.h"
#include <cassert>
#include <iostream>

static void testBinaryTree()
{
    BinaryTree tree;
    int pre[] = {1,2,4,5,3};
    int in[] = {4,2,5,1,3};
    tree.buildFromPreorderInorder(pre,in,5);
    int a[16]={}, b[16]={}, na=0, nb=0;
    tree.preorderRecursive(a,na);
    tree.preorderIterative(b,nb,16);
    assert(na==5 && nb==5);
    for(int i=0;i<na;++i) assert(a[i]==b[i]);
    tree.inorderRecursive(a,na);
    assert(na==5 && a[0]==4 && a[4]==3);
    assert(tree.height()==3);
    assert(tree.diameter()==4);
}
static void testBST()
{
    BST tree;
    int values[]={50,30,70,20,40,60,80};
    for(int v:values) tree.insert(v);
    int path[16]={}, length=0;
    assert(tree.search(40,path,&length));
    assert(!tree.search(999,path,&length));
    assert(tree.deleteValue(20));
    assert(tree.deleteValue(30));
    assert(tree.deleteValue(50));
    assert(!tree.deleteValue(999));
    int low=0,high=0;
    assert(tree.findMinimum(&low) && low==40);
    assert(tree.findMaximum(&high) && high==80);
    tree.clear();
}
static void testAVL()
{
    const int cases[4][3]={{30,20,10},{10,20,30},{30,10,20},{10,30,20}};
    for(int c=0;c<4;++c)
    {
        AVLTree tree;
        for(int i=0;i<3;++i) tree.insert(cases[c][i]);
        assert(tree.isBalanced());
        assert(tree.getRoot()->data==20);
        assert(tree.kth(1)==10 && tree.kth(2)==20 && tree.kth(3)==30);
        assert(tree.rank(20)==2);
        assert(tree.countInRange(10,20)==2);
        tree.remove(20);
        assert(tree.isBalanced());
    }
}
static void testHeap()
{
    MaxHeap heap(2);
    int values[]={3,1,9,7,2,8};
    heap.loadArray(values,6);
    heap.buildMaxHeap();
    assert(heap.isMaxHeap());
    int maximum=-1;
    assert(heap.extractMax(&maximum) && maximum==9);
    assert(heap.isMaxHeap());
    heap.loadArray(values,6);
    heap.heapSort();
    int sortedExpected[6]={1,2,3,7,8,9};
    for(int i=0;i<6;++i){int value=-1;assert(heap.getValueAt(i,&value));assert(value==sortedExpected[i]);}
}
int main()
{
    testBinaryTree();
    testBST();
    testAVL();
    testHeap();
    std::cout << "ALL MODEL TESTS PASSED" << std::endl;
    return 0;
}