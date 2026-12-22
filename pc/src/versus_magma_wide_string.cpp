// versus_magma_wide_string.cpp -- the Magma library's wide string, instantiated whole

#include "versus_magma_containers.h"

template class std::basic_string<wchar_t, std::char_traits<wchar_t>, MagmaAllocator<wchar_t> >;
