// name_init.cpp -- FName::StaticInit
//
// Core name table initialization for Steam Versus. The shipped editor retains
// the FName::StaticInit guard. Its Hardcode callee handles repeated indices.

#include "../build.h"
#include "../object/object_flags.h"
#include "../object/name_registry.h"
#include "name_table.h"
#include "array_shrink.h"

extern "C" void *__cdecl memset(void *Destination, int Value, unsigned int Count);
#pragma intrinsic(memset)

void LoadNamesFromFile();  // Reads FNames.txt after the built-in names.

enum { NativeName = RF_Native | 0x800, NativeNameWith0400 = NativeName | 0x400, RF_Suppress = 0x1000 };

// Equal spellings can have different addresses in the writable retail name data.
#define REGISTER_NAME(symbol, index, flags, text) TCHAR NameText_##symbol[] = L##text;
#include "../object/hardcoded_names.inl"
#undef REGISTER_NAME

void FName::StaticInit()
{
    memset(FName::NameHash, 0, sizeof(FName::NameHash));
    Initialized = 1;

#define REGISTER_NAME(symbol, index, flags, text) Hardcode(AllocateNameEntry(NameText_##symbol, index, flags, 0));
#include "../object/hardcoded_names.inl"
#undef REGISTER_NAME

    LoadNamesFromFile();
    FName::Names.FArray::Shrink(sizeof(FNameEntry *));

    // The release executable still compares every pair in a bucket.
    for (DWORD i = 0; i < sizeof(FName::NameHash) / sizeof(FName::NameHash[0]); ++i) {
        for (FNameEntry *first = FName::NameHash[i]; first; first = first->HashNext) {
            for (FNameEntry *other = first->HashNext; other; other = other->HashNext)
                _wcsicmp(first->Name, other->Name);
        }
    }

    FName::Names(NAME_DevNetTraffic)->Flags |= RF_Suppress;
}
