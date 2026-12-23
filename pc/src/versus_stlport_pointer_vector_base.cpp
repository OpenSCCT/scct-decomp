// versus_stlport_pointer_vector_base.cpp -- the storage of the ubi.com library's pointer vectors

#include "versus_stlport_vector.h"

template class _STL::_Vector_base<void*, ExtAlloc::Allocator<void*> >;
