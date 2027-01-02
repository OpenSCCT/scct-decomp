// string_cleanup.h -- how the files of some menus end a string that they see in full
#ifndef CAMPAIGN_MENUS_STRING_CLEANUP_H
#define CAMPAIGN_MENUS_STRING_CLEANUP_H

#include "../core/containers.h"

// Characters end without a destructor, so that the loop over them is left out. core/packed_file_table.cpp has the
// same function.
// VIEW: part of TArray, to be joined with core/containers.h
template<> inline void TArray<TCHAR>::Remove(INT Index, INT Count)
{
    TArrayStorage<TCHAR>::Remove(Index, Count, sizeof(TCHAR));
}

#endif // CAMPAIGN_MENUS_STRING_CLEANUP_H
