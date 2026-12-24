// text_numbers.h -- how the ubi.com library adds numbers to a text

#ifndef CAMPAIGN_UBI_TEXT_NUMBERS_H
#define CAMPAIGN_UBI_TEXT_NUMBERS_H

#include <stdio.h>

#include "data_text.h"

// operator<<: adds a number, written as text.
inline clDataText& __stdcall operator<<( clDataText& Output, int Value )
{
    char Digits[32];

    sprintf( Digits, "%d", Value );
    Output.append( Digits );
    return Output;
}

inline clDataText& __stdcall operator<<( clDataText& Output, short Value )
{
    return Output << (int)Value;
}

inline clDataText& __stdcall operator<<( clDataText& Output, unsigned Value )
{
    char Digits[32];

    sprintf( Digits, "%u", Value );
    Output.append( Digits );
    return Output;
}

#endif
