// interface_wide_string.cpp -- the Magma library's wide string, instantiated whole

#include "interface_containers.h"

template class std::basic_string<wchar_t, std::char_traits<wchar_t>, MagmaAllocator<wchar_t> >;
