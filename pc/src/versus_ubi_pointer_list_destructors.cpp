// versus_ubi_pointer_list_destructors.cpp -- the destructors of the ubi.com library's owned lists
//
// The type information of the image names the lists: clPointerList over clGameMessage (vtable
// 0x10be1a90) and over clMemoryElement (0x10be1ea0).

#include "versus_cl_message.h"
#include "versus_ubi_fifo.h"

// clPointerList<clGameMessage*>::~clPointerList
template class clPointerList<clGameMessage*>;

// clPointerList<clMemoryElement*>::~clPointerList
template class clPointerList<clMemoryElement*>;
