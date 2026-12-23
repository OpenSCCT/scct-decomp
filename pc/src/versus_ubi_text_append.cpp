// versus_ubi_text_append.cpp -- the append of the ubi.com library's text

#include "versus_ubi_string.h"

// The function below is scaffolding, not part of the unit: it makes the compiler emit
// basic_string::_M_append, which moves the storage when the added range does not fit.
void AddText( clDataText& Text, const char* Added )
{
    Text.append( Added );
}
