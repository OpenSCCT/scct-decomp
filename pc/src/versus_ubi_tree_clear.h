// versus_ubi_tree_clear.h -- the ubi.com library's red-black tree, as its clear() uses it

#ifndef VERSUS_UBI_TREE_CLEAR_H
#define VERSUS_UBI_TREE_CLEAR_H

// guess: the node and tree layouts (colour first, then parent, left and right, then the
// value; a header pointer followed by the node count) and the order of the stores are those
// of STLport's _Rb_tree. Every name here is descriptive and invented.
void __stdcall UbiReleaseNode( void* Node ) throw();

// The library's unlink function: takes a node out of a tree given the header's root,
// leftmost and rightmost links, rebalances, and returns the node to free.
void* __cdecl UbiTreeUnlinkNode( void* Node, void*& Root, void*& Leftmost, void*& Rightmost );

template <class T>
struct TUbiTreeNode {
    int Color;
    TUbiTreeNode<T>* Parent;
    TUbiTreeNode<T>* Left;
    TUbiTreeNode<T>* Right;
    T Value;
};

template <class T>
class TUbiTree {
public:
    void Clear();
    void EraseBranch( TUbiTreeNode<T>* Node );
    void Erase( TUbiTreeNode<T>* Position );

    TUbiTreeNode<T>* Header;
    unsigned int Count;
};

// TUbiTree::EraseBranch: destroys and frees a subtree without rebalancing.
template <class T>
inline void TUbiTree<T>::EraseBranch( TUbiTreeNode<T>* Node )
{
    while ( Node != 0 ) {
        TUbiTreeNode<T>* Left;

        EraseBranch( Node->Right );
        Left = Node->Left;
        ( &Node->Value )->~T();
        UbiReleaseNode( Node );
        Node = Left;
    }
}

// TUbiTree::Clear: frees every node and leaves the header describing an empty tree.
template <class T>
inline void TUbiTree<T>::Clear()
{
    if ( Count != 0 ) {
        EraseBranch( Header->Parent );
        Header->Left = Header;
        Header->Parent = 0;
        Header->Right = Header;
        Count = 0;
    }
}

// TUbiTree::Erase: unlinks one node, destroys its value, frees it and counts it out.
template <class T>
inline void TUbiTree<T>::Erase( TUbiTreeNode<T>* Position )
{
    TUbiTreeNode<T>* Node = (TUbiTreeNode<T>*)UbiTreeUnlinkNode( Position,
        (void*&)Header->Parent, (void*&)Header->Left, (void*&)Header->Right );

    ( &Node->Value )->~T();
    UbiReleaseNode( Node );
    --Count;
}

#endif
