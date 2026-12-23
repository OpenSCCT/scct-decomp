// versus_core_names.h -- names: indices into the engine's global name table
#ifndef VERSUS_CORE_NAMES_H
#define VERSUS_CORE_NAMES_H

// unreal_name.h declares the Campaign's names. What still reaches it must not declare them again.
#define UNREAL_NAME_H

#include "versus_build.h"
#include "unreal_types.h"

template<class T> class TArray;

// Hardcoded names, by their index in the name table.
enum EName {
#define REGISTER_NAME(Symbol, Index, Flags, Text) NAME_##Symbol = Index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

// The names that a state can switch off: one bit of its 64-bit mask each. Both names are invented.
enum { NAME_ProbeFirst = NAME_Spawned, NAME_ProbeEnd = NAME_ProbeFirst + 64 };

// What a name constructed from text does when the table lacks it.
enum EFindName { FNAME_Find, FNAME_Add, FNAME_Intrinsic };

// One entry of the name table.
struct FNameEntry {
    INT         Index;
    DWORD       Flags;
    FNameEntry *HashNext;   // the next entry of the same hash bucket
    TCHAR       Name[64];   // the text; an entry is allocated only as long as it needs
};

// An index into the global name table.
class FName {
public:
    INT Index;

    FName() {}
    FName(EName Name) : Index(Name) {}
    FName(INT InIndex) : Index(InIndex) {}
    FName(const TCHAR *Name, EFindName FindType = FNAME_Add);

    INT GetIndex() const { return Index; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }

    // These read the table: versus_core_name_table.h has their bodies.
    const TCHAR *operator*() const;
    DWORD GetFlags() const;
    void SetFlags(DWORD Flags) const;
    static INT GetMaxNames();                   // the size of the table, free entries included
    static FNameEntry *GetEntry(INT InIndex);
    static UBOOL SafeSuppressed(EName Event);   // whether log output under this name is off

    static void StaticInit();
    static void Hardcode(FNameEntry *AutoName);

    static UBOOL                Initialized;    // the name table exists
    static TArray<FNameEntry *> Names;          // the table, by index
    static TArray<INT>          Available;      // free indices
    static FNameEntry          *NameHash[4096];
};

#endif // VERSUS_CORE_NAMES_H
