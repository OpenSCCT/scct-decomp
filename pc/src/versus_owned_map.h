// versus_owned_map.h -- a red-black tree map that owns the objects it maps to
#ifndef VERSUS_OWNED_MAP_H
#define VERSUS_OWNED_MAP_H

struct FOwnedObject {
    virtual ~FOwnedObject();
};

struct FTreeNode {
    unsigned char Color;
    FTreeNode* Parent;
    FTreeNode* Left;
    FTreeNode* Right;
    int Key;
    FOwnedObject* Value;
};

FTreeNode* __cdecl NextTreeNode(FTreeNode* Node);
FTreeNode* __cdecl UnlinkTreeNode(FTreeNode* Node, FTreeNode*& Root, FTreeNode*& Leftmost,
    FTreeNode*& Rightmost);
void __stdcall ReleaseTreeNode(void* Node);

struct FTreeCursor {
    FTreeNode* Node;

    FTreeCursor(FTreeNode* InNode) : Node(InNode) {}
    FTreeCursor(const FTreeCursor& Other);
    FTreeNode* operator++(int)
    {
        FTreeNode* Start = Node;
        Node = Successor(Node);
        return Start;
    }
    static FTreeNode* Successor(FTreeNode* Node)
    {
        if (Node->Right != 0) {
            Node = Node->Right;
            while (Node->Left != 0) {
                Node = Node->Left;
            }
        } else {
            FTreeNode* Up = Node->Parent;
            while (Node == Up->Right) {
                Node = Up;
                Up = Up->Parent;
            }
            if (Node->Right != Up) {
                Node = Up;
            }
        }
        return Node;
    }
};

struct FTreeAllocator {
    ~FTreeAllocator() {}
};

struct FTree : FTreeAllocator {
    FTreeNode* Header;
    int NodeCount;

    // FAKEMATCH: the original destructor is clear() and the release of the head node; clear()
    // is spelled out again here because the retail destructor releases each node directly
    // where the range erase goes through Deallocate.
    ~FTree()
    {
        if (NodeCount != 0) {
            FTreeNode* Node = Header->Parent;
            while (Node != 0) {
                EraseBranch(Node->Right);
                FTreeNode* Next = Node->Left;
                ReleaseTreeNode(Node);
                Node = Next;
            }
            Header->Left = Header;
            Header->Parent = 0;
            Header->Right = Header;
            NodeCount = 0;
        }
        ReleaseTreeNode(Header);
    }
    FTreeCursor End()
    {
        return FTreeCursor(Header);
    }

    FTreeCursor Begin();
    void EraseBranch(FTreeNode* Node);
    void Deallocate(FTreeNode* Node, int Count);
    void Clear()
    {
        if (NodeCount != 0) {
            FTreeNode* Node = Header->Parent;
            while (Node != 0) {
                EraseBranch(Node->Right);
                FTreeNode* Next = Node->Left;
                Deallocate(Node, 1);
                Node = Next;
            }
            Header->Left = Header;
            Header->Parent = 0;
            Header->Right = Header;
            NodeCount = 0;
        }
    }
    void Erase(FTreeNode* Position)
    {
        ReleaseTreeNode(UnlinkTreeNode(Position, Header->Parent, Header->Left, Header->Right));
        --NodeCount;
    }
    void Erase(FTreeCursor First, const FTreeCursor& Last)
    {
        if (First.Node == Header->Left && Last.Node == Header) {
            Clear();
        } else {
            while (First.Node != Last.Node) {
                Erase(First++);
            }
        }
    }
};

struct FTreeMap {
    FTree Tree;

    ~FTreeMap() {}

    void Erase(FTreeCursor First, const FTreeCursor& Last)
    {
        Tree.Erase(First, Last);
    }
};

class TOwnedMap : public FTreeMap {
public:
    virtual ~TOwnedMap();
    virtual void Unk04();
    virtual void Unk08();
    virtual int EraseRange(FTreeCursor First, FTreeCursor Last);
    void Clear()
    {
        EraseRange(Tree.Begin(), Tree.End());
    }

};

#endif
