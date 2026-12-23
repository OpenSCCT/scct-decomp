// versus_mgm_wide_string_copy.cpp -- reallocation of the Magma library's wide string

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// std::basic_string<wchar_t> over the Magma allocator: every member, among them _Copy.
template class std::basic_string<wchar_t, std::char_traits<wchar_t>, MagmaAllocator<wchar_t> >;
