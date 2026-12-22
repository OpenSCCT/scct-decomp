// versus_cl_message_lists.cpp -- the list members that the ubi.com library's lists of messages
// instantiate
#include "versus_cl_message_queue.h"

class clConnectElem;

template class clPointerList<clGameMessage*>;
template class clPointerList<clSendElement*>;
template class clPointerList<clRcvElement*>;
template class _STL::_List_base<clConnectElem*, ExtAlloc::Allocator<clConnectElem*> >;
