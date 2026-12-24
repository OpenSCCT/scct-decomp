// name.h -- names: indices into the engine's global name table
#ifndef CAMPAIGN_OBJECT_NAME_H
#define CAMPAIGN_OBJECT_NAME_H

#define UNREAL_NAME_H                   // this header takes the place of unreal_name.h

#include "../core/containers.h"

// Hardcoded names, by their index in the name table.
enum EName {
#define REGISTER_NAME(Symbol, Index, Flags, Text) NAME_##Symbol = Index,
#include "hardcoded_names.inl"
#undef REGISTER_NAME
    NAME_ForceDword = 0x7fffffff        // the name is invented
};

// The names that a state can switch off: one bit of its 64-bit mask each. Both names are invented.
enum { NAME_ProbeFirst = NAME_Spawned, NAME_ProbeEnd = NAME_ProbeFirst + 64 };

// What a name constructed from text does when the table lacks it.
enum EFindName { FNAME_Find, FNAME_Add, FNAME_Intrinsic };

// FNameEntry::Flags. The names are invented.
enum {
    NAMEFLAG_00000400 = 0x00000400,     // on 122 of the hardcoded names
    NAMEFLAG_Suppress = 0x00001000,     // log output under this name is off
    NAMEFLAG_Native   = 0x04000000      // the program itself uses the name
};

// One entry of the name table. The text is one byte a character, unlike in the Versus executable.
struct FNameEntry {
    INT         Index;
    DWORD       Flags;                  // NAMEFLAG_ bits
    FNameEntry *HashNext;               // the next entry of the same hash bucket
    ANSICHAR    Name[1];                // the text; each entry is allocated to fit it
};

// The ring of 1024 buffers that names are widened into, and the index of the next one. The names are invented.
extern TCHAR GNameTexts[1024][100];     // 0x112d7fb8
extern INT GNameTextIndex;              // 0x1130dfbc

// An index into the global name table.
struct FName {
    INT Index;

    FName() {}
    FName(EName Name) : Index(Name) {}
    FName(const TCHAR *Name, EFindName FindType = FNAME_Add);   // 0x3d4790

    INT GetIndex() const { return Index; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }

    // The text, widened into the next buffer of the ring.
    const TCHAR *operator*() const
    {
        TCHAR *Buffer = GNameTexts[GNameTextIndex];
        GNameTextIndex = (GNameTextIndex + 1) % 1024;
        return CopyAnsiToUnicode(Buffer, Names(Index)->Name);
    }
    DWORD GetFlags() const { return Names(Index)->Flags; }
    // Whether log output under this name is off.
    static UBOOL SafeSuppressed(EName Index) { return Initialized && (Names(Index)->Flags & NAMEFLAG_Suppress); }

    static void StaticInit();                                   // 0x3d4970
    static void Hardcode(FNameEntry *AutoName);                 // 0x3d46d0

    static UBOOL                Initialized;    // 0x1130dfb8: the name table exists
    static TArray<FNameEntry *> Names;          // 0x1130dfc0: the table, by index
    static TArray<INT>          Available;      // 0x1130dfcc: free indices
    static FNameEntry          *NameHash[4096]; // 0x11309fb8
};

FNameEntry *AllocateNameEntry(const TCHAR *Name, INT Index, DWORD Flags, FNameEntry *HashNext);     // 0x3d42d0

#endif // CAMPAIGN_OBJECT_NAME_H
