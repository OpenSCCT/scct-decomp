// name_list_archive.cpp -- a list of names in an archive
#include "../core/array_archive.h"
#include "name.h"

// Empty is a function of its own here (0x3d87c0).
// VIEW: part of TSArray, to be joined with core/containers.h
template<> void TSArray<FName>::Empty(INT Slack);

// operator<< of a list of names (0x3d9ed0), which UEnum and UClass store
template FArchive &operator<<(FArchive &Ar, TSArray<FName> &Array);
