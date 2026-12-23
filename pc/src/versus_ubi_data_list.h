// versus_ubi_data_list.h -- the pieces of data the ubi.com library's messages are made of

#ifndef VERSUS_UBI_DATA_LIST_H
#define VERSUS_UBI_DATA_LIST_H

#include "versus_ubi_data_text.h"

#include "versus_ubi_pointer_list.h"

// operator<<: adds a text to a text.
inline clDataText& __stdcall operator<<( clDataText& Output, const clDataText& Text )
{
    Output.append( Text );
    return Output;
}

inline clDataText& __stdcall operator<<( clDataText& Output, const char* Text )
{
    Output.append( Text );
    return Output;
}

#include "versus_ubi_data_classes.h"

#endif
