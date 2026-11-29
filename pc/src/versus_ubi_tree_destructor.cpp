// versus_ubi_tree_destructor.cpp -- destructor of the ubi.com library's red-black tree

// guess: the node and tree layouts (colour first, then parent, left and right; a header
// pointer followed by the node count), the order of the stores and the base that owns the
// header node are those of STLport's _Rb_tree. Every name here is descriptive and invented.
struct UbiTreeNode {
    int Color;
    UbiTreeNode* Parent;
    UbiTreeNode* Left;
    UbiTreeNode* Right;
};

// The release function cannot throw: the destructor stores no unwind state before the
// header is freed.
void __stdcall UbiReleaseNode( void* Node ) throw();

class UbiTreeBase {
public:
    ~UbiTreeBase()
    {
        UbiReleaseNode( Header );
    }

    UbiTreeNode* Header;
};

class UbiTree : public UbiTreeBase {
public:
    ~UbiTree();
    void Clear();
    void EraseBranch( UbiTreeNode* Node );

    unsigned int Count;
};

// UbiTree::EraseBranch: frees a subtree without rebalancing.
inline void UbiTree::EraseBranch( UbiTreeNode* Node )
{
    while ( Node != 0 ) {
        UbiTreeNode* Left;

        EraseBranch( Node->Right );
        Left = Node->Left;
        UbiReleaseNode( Node );
        Node = Left;
    }
}

// UbiTree::Clear: frees every node and leaves the header describing an empty tree.
inline void UbiTree::Clear()
{
    if ( Count != 0 ) {
        EraseBranch( Header->Parent );
        Header->Left = Header;
        Header->Parent = 0;
        Header->Right = Header;
        Count = 0;
    }
}

// UbiTree::~UbiTree: clears the tree; the base then frees the header node.
UbiTree::~UbiTree()
{
    Clear();
}
