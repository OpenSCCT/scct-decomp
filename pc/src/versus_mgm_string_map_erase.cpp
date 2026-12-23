// versus_mgm_string_map_erase.cpp -- range erase of a string-keyed std::map of pointers

#include "versus_build.h"
#include <map>
#include <string>
#include "versus_mgm_contents.h"


// std::map<std::string, MgmArea *>: every member of its tree, among them
// erase(iterator, iterator).
template class std::_Tree<std::_Tmap_traits<std::string, MgmArea *, std::less<std::string>,
    std::allocator<std::pair<const std::string, MgmArea *> >, false> >;
