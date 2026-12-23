// versus_core_name_table.h -- the members of FName that read the name table
//
// TArray must be complete before this header.
#ifndef VERSUS_CORE_NAME_TABLE_H
#define VERSUS_CORE_NAME_TABLE_H

#include "versus_core_names.h"

// A bit of FNameEntry::Flags. The name is invented.
enum { NameFlag_Suppressed = 0x00001000 };      // log output under this name is off

// FName::operator* -- the text of the name.
inline const TCHAR *FName::operator*() const { return Names(Index)->Name; }

// FName::GetFlags
inline DWORD FName::GetFlags() const { return Names(Index)->Flags; }

// FName::SetFlags
inline void FName::SetFlags(DWORD Flags) const { Names(Index)->Flags |= Flags; }

// FName::SafeSuppressed
inline UBOOL FName::SafeSuppressed(EName Event)
{
    return Initialized && (Names(Event)->Flags & NameFlag_Suppressed);
}

#endif // VERSUS_CORE_NAME_TABLE_H
