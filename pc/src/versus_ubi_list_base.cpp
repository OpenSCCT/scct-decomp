// versus_ubi_list_base.cpp -- the constructor of the list under the ubi.com library's lists of
// pointers; the constructor of the proxy in it stands on its own at file offset 0x23a040
#include "versus_ubi_data.h"

template class _STL::_List_base<clData*, ExtAlloc::Allocator<clData*> >;
