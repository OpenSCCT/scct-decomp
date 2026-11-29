// versus_key_tree_insert.cpp -- insert a value with an unsigned key into a red-black tree
#include "versus_build.h"

struct FKeyTreeValue {
    unsigned int Key;
};

struct FKeyTreeNode {
    unsigned char Color;
    FKeyTreeNode* Parent;
    FKeyTreeNode* Left;
    FKeyTreeNode* Right;
    FKeyTreeValue Value;
};

FKeyTreeNode* __cdecl PreviousKeyTreeNode(FKeyTreeNode* Node);
void __cdecl RebalanceKeyTree(FKeyTreeNode* Node, FKeyTreeNode*& Root);

struct FKeyTreeCursor {
    FKeyTreeNode* Node;

    FKeyTreeCursor(FKeyTreeNode* InNode) : Node(InNode) {}
};

struct FKeyTreeInsertResult {
    FKeyTreeCursor Position;
    bool bInserted;

    FKeyTreeInsertResult(FKeyTreeCursor InPosition, bool bInInserted)
        : Position(InPosition), bInserted(bInInserted) {}
};

struct FKeyTree {
    FKeyTreeNode* Header;
    int NodeCount;

    FKeyTreeNode* CreateNode(const FKeyTreeValue& Value);
    FKeyTreeCursor Insert(FKeyTreeNode* Child, FKeyTreeNode* Parent, const FKeyTreeValue& Value,
        FKeyTreeNode* RightHint = 0)
    {
        FKeyTreeNode* Node;

        if (Parent == Header
            || (RightHint == 0 && (Child != 0 || Value.Key < Parent->Value.Key))) {
            Node = CreateNode(Value);
            Parent->Left = Node;
            if (Parent == Header) {
                Header->Parent = Node;
                Header->Right = Node;
            } else if (Parent == Header->Left) {
                Header->Left = Node;
            }
        } else {
            Node = CreateNode(Value);
            Parent->Right = Node;
            if (Parent == Header->Right) {
                Header->Right = Node;
            }
        }
        Node->Parent = Parent;
        Node->Left = 0;
        Node->Right = 0;
        RebalanceKeyTree(Node, Header->Parent);
        ++NodeCount;
        return FKeyTreeCursor(Node);
    }
    FKeyTreeInsertResult InsertUnique(const FKeyTreeValue& Value);
};

// FKeyTree::InsertUnique
// Finds where the key belongs; inserts a node unless an equal key is present, and returns the
// position with a flag saying whether a node was inserted.
FKeyTreeInsertResult FKeyTree::InsertUnique(const FKeyTreeValue& Value)
{
    FKeyTreeNode* Parent = Header;
    FKeyTreeNode* Child = Header->Parent;
    bool bLess = true;

    while (Child != 0) {
        Parent = Child;
        bLess = Value.Key < Child->Value.Key;
        Child = bLess ? Child->Left : Child->Right;
    }
    FKeyTreeCursor Position = FKeyTreeCursor(Parent);
    if (bLess) {
        if (Position.Node == Header->Left) {
            return FKeyTreeInsertResult(Insert(Parent, Parent, Value), true);
        } else {
            Position.Node = PreviousKeyTreeNode(Position.Node);
        }
    }
    if (Position.Node->Value.Key < Value.Key) {
        return FKeyTreeInsertResult(Insert(Child, Parent, Value), true);
    }
    return FKeyTreeInsertResult(Position, false);
}
