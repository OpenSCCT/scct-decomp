// versus_ubi_tree_clear.cpp -- clear() of the ubi.com library's red-black trees

#include "versus_ubi_tree_clear.h"

// A tree value whose destructor is a function of its own; the copies in the image name
// different value types, none identified.
class UbiTreeValue {
public:
    ~UbiTreeValue();

    int unk_0;
};

// TUbiTree<int>::Clear and TUbiTree<UbiTreeValue>::Clear
template class TUbiTree<int>;
template class TUbiTree<UbiTreeValue>;
