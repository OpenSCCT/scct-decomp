// versus_object_tree_destroy.cpp -- destroy a tree of objects
#include "versus_build.h"
#include "versus_object_tree.h"

// FObjectTree::~FObjectTree
// Destroys the value of every node, releases the nodes and then the head node.
FObjectTree::~FObjectTree()
{
    Clear();
    ReleaseTreeNode(Header);
}
