// versus_ubi_text_element_construct.cpp -- the copy of a text into storage that holds none yet

#include "versus_ubi_text_elements.h"
#include "versus_ubi_ladder_results.h"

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

// AddName: a use of a text vector that makes the compiler emit _STL::_Construct.
void AddName( ExtAlloc::vector<clText>& Names, const clText& Name )
{
    Names.push_back( Name );
}

// AddProperty: a use of the text map; it settles the order the compiler takes the string's
// members in.
bool AddProperty( ExtAlloc::map<clText, clText>& Properties, const clText& Name )
{
    return Properties.insert( _STL::make_pair( Name, Name ) ).second;
}
