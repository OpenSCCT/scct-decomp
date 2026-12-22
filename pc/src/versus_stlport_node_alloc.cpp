// versus_stlport_node_alloc.cpp -- the functions of STLport's node allocator and its spin lock

#include "versus_stlport_node_alloc.h"

template struct _STL::_STL_mutex_spin<0>;
template class _STL::_Node_Alloc_Lock<true, 0>;
template class _STL::__node_alloc<true, 0>;
