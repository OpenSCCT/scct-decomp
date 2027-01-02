// skin_list_archives.cpp -- how a package stores the sections and the numbered lists of a skin
#include "skeletal_views.h"
#include "../core/array_archive.h"

FArchive &operator<<(FArchive &Ar, FSkinSection &Section);                                  // 0xf30e0

// Retail calls these in the code of this file.
template<> void TArray<FNumberedList>::Empty(INT Slack);                                    // 0xeab00
template<> void TArray<FSkinSection>::Empty(INT Slack);                                     // 0xfe6e0
void *operator new(size_t Size, TArray<FNumberedList> &Array);                              // 0xdefa0
void *operator new(size_t Size, TArray<FSkinSection> &Array);                               // 0xda4f0

// operator<<: a list of numbers with one more number
inline FArchive &operator<<(FArchive &Ar, FNumberedList &List)
{
    return Ar << List.Numbers << List.unk_c;
}

// operator<<: the lists of a mesh
template FArchive &operator<<(FArchive &Ar, TArray<FNumberedList> &Array);

// operator<<: the sections of a mesh
template FArchive &operator<<(FArchive &Ar, TArray<FSkinSection> &Array);
