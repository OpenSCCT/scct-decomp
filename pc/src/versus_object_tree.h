// versus_object_tree.h -- a red-black tree whose nodes hold objects that need destroying
#ifndef VERSUS_OBJECT_TREE_H
#define VERSUS_OBJECT_TREE_H

#include "versus_owned_map.h"

struct FTreeObject {
    // FAKEMATCH: the original is most likely the destructor of the node's value. Retail calls a
    // function shaped like a scalar deleting destructor directly, passing 0; 12.00.8804 emits
    // no such call for an explicit destructor call (it calls through the vtable, or calls the
    // plain destructor when the call is qualified), so the call is spelled as a member here.
    void* DestroyValue(unsigned int Flags);
};

struct FObjectTreeNode {
    unsigned char Color;
    FObjectTreeNode* Parent;
    FObjectTreeNode* Left;
    FObjectTreeNode* Right;
    FTreeObject Value;
};

struct FObjectTreeAllocator {
    ~FObjectTreeAllocator() {}
};

struct FObjectTree : FObjectTreeAllocator {
    FObjectTreeNode* Header;
    int NodeCount;

    ~FObjectTree();
    void EraseBranch(FObjectTreeNode* Node);
    void Clear()
    {
        if (NodeCount != 0) {
            FObjectTreeNode* Node = Header->Parent;
            while (Node != 0) {
                EraseBranch(Node->Right);
                FObjectTreeNode* Next = Node->Left;
                Node->Value.DestroyValue(0);
                ReleaseTreeNode(Node);
                Node = Next;
            }
            Header->Left = Header;
            Header->Parent = 0;
            Header->Right = Header;
            NodeCount = 0;
        }
    }
};

#endif
