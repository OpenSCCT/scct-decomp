// data_list.h -- the pieces of data the ubi.com library's messages are made of

#ifndef CAMPAIGN_UBI_DATA_LIST_H
#define CAMPAIGN_UBI_DATA_LIST_H

#include "data_text.h"

#include "pointer_list.h"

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

#include "data_classes.h"

#endif
