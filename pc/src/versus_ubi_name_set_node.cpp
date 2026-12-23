// versus_ubi_name_set_node.cpp -- a node of the names the ubi.com lobby client picks rooms by

#include "versus_ubi_text_stl.h"

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

namespace _STL {
    // FAKEMATCH: the original is the header's template, which gets the tag for __copy_aux from
    // _BothPtrType. The program makes the tag in place here.
    template <>
    inline char* uninitialized_copy( char* First, char* Last, char* Result )
    {
        return __copy_aux( First, Last, Result, __true_type() );
    }
}

typedef _STL::_Rb_tree<clDataText, clDataText, _STL::_Identity<clDataText>,
    _STL::less<clDataText>, ExtAlloc::Allocator<clDataText> > NameTree;

// The two functions below are scaffolding, not part of the units: the compiler reaches the node's
// function through the insertion in the second, after it has copied a text for the first.
void AddText(
    ExtAlloc::map<int, clDataText>& Texts, const _STL::pair<const int, clDataText>& Text )
{
    Texts.insert( Text );
}

void AddName( NameTree& Names, const char* Text )
{
    clDataText Name( Text );

    Names.insert_unique( Name );
}
