// versus_ubi_config_pairs.cpp -- the elements of the settings maps: a name and what it stands for

#include "versus_ubi_config_file.h"

namespace _STL {
    // FAKEMATCH: the original is the library's template, which reaches __copy_trivial through
    // its choices by type.
    // uninitialized_copy: copies characters into storage that holds none yet.
    template <>
    inline char* uninitialized_copy( char* First, char* Last, char* Result )
    {
        return (char*)__copy_trivial( First, Last, Result );
    }
}

// pair::pair: the elements the two maps put in for a name they do not have.
template struct _STL::pair<const clDataText, clElement*>;
template struct _STL::pair<const clDataText, clSection*>;
