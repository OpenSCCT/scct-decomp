// versus_mgm_strings.cpp -- std::string members over the Magma allocator

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// basic_string::append(const basic_string &, pos, count)
template MagmaString &MagmaString::append(const MagmaString &, size_t, size_t);

// basic_string::append(const char *, count)
template MagmaString &MagmaString::append(const char *, size_t);

// operator+(const basic_string &, const char *)
template MagmaString std::operator+(const MagmaString &, const char *);

// basic_string::substr(pos, count)
template MagmaString MagmaString::substr(size_t, size_t) const;
