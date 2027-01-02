// stream_directory.cpp -- FStreamDirectory: the list of what the stream files of textures or static meshes hold
#include "stream_directory.h"
#include "../core/array_archive.h"

// Its own function in the binary (0x1ac190)
template<> void *operator new<FStreamEntry>(size_t Size, TArray<FStreamEntry> &Array);

// Reads or writes what a stream file holds for one texture or mesh.
FArchive &operator<<(FArchive &Ar, FStreamEntry &Entry)
{
    if (Ar.GetPackageVer() < 89) {
        INT Old;
        Ar << Entry.Name << Entry.Offset << Entry.Size << Old << Entry.SaveCount;
    } else {
        Ar << Entry.Name << Entry.Offset << Entry.Size << Entry.SaveCount;
    }
    if (Ar.GetPackageVer() >= 82)
        Ar << Entry.File;
    if (Ar.GetPackageVer() >= 94)
        Ar << Entry.unk_28;
    if (Ar.GetPackageVer() >= 101)
        Ar << Entry.unk_2c << Entry.unk_30 << Entry.unk_34;
    return Ar;
}

// TMap::FindRef of the map from names to entries: the entry of a name, or none
template FStreamEntry *TMap<FName, FStreamEntry *>::FindRef(const FName &);
// TMapBase::Add of the map from names to entries
template FStreamEntry *&TMapBase<FName, FStreamEntry *>::Add(const FName &, FStreamEntry *const &);
// TMap::Set of the map from names to entries
template FStreamEntry *&TMap<FName, FStreamEntry *>::Set(const FName &, FStreamEntry *const &);
// TMapBase::Empty of the map from names to entries: no pairs, and a table for eight values
template void TMapBase<FName, FStreamEntry *>::Empty();
// TArray::Empty of the entries
template void TArray<FStreamEntry>::Empty(INT);

// FStreamDirectory::FindEntry: the entry of an object by its name. The name of the function is invented.
FStreamEntry *FStreamDirectory::FindEntry(const FName &Name) { return Map.FindRef(Name); }

// FStreamDirectory::BuildMap: fills the map with the names of all entries. The name of the function is invented.
void FStreamDirectory::BuildMap()
{
    Map.Empty();
    for (INT i = 0; i < Entries.Num(); i++) {
        FStreamEntry *Entry = &Entries(i);
        Map.Set(FName(*Entry->Name), Entry);
    }
}

// FStreamDirectory::Reset: forgets all entries. The name of the function is invented.
void FStreamDirectory::Reset()
{
    Entries.Empty();
    Files.Empty();
    Map.Empty();
}

// FStreamDirectory::Serialize: reads or writes the directory
void FStreamDirectory::Serialize(FArchive &Ar)
{
    Version = SaveVersion;
    if (Ar.IsLoading()) {
        Ar << Version;
        Entries.Empty();
        Ar << Entries;
        TArray<FString> OldFiles;
        if (Version >= 3 && Version < 5)
            Ar << OldFiles;
        BuildMap();
        Files.Empty();
        if (Version >= 4)
            Ar << Files;
    } else if (Ar.IsSaving()) {
        Ar << Version;
        Ar << Entries;
        Ar << Files;
    }
}
