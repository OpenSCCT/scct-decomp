// number_trees.cpp -- the trees with a number as their key that a list of connections keeps

#include "connect_elem.h"
#include "tree_rebalance.h"

template class _STL::_Rb_tree<int, _STL::pair<const int, clConnectElem*>,
    _STL::_Select1st<_STL::pair<const int, clConnectElem*> >, _STL::less<int>,
    ExtAlloc::Allocator<_STL::pair<const int, clConnectElem*> > >;

template class _STL::_Rb_tree<int, _STL::pair<const int, int>,
    _STL::_Select1st<_STL::pair<const int, int> >, _STL::less<int>,
    ExtAlloc::Allocator<_STL::pair<const int, int> > >;
