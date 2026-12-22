// versus_name_entry_serialize.cpp -- a name table entry in a package file

#include "versus_core_text.h"
#include "versus_file_manager.h"

enum { NAME_SIZE = 64 };

inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline TCHAR FromAnsi(BYTE Char) { return Char; }
inline FArchive &operator<<(FArchive &Ar, BYTE &Value) { return Ar.ByteOrderSerialize(&Value, 1); }
inline FArchive &operator<<(FArchive &Ar, DWORD &Value) { return Ar.ByteOrderSerialize(&Value, 4); }

FArchive &operator<<(FArchive &Ar, FString &Text);

// operator<<(FArchive &, FNameEntry &)
FArchive &operator<<(FArchive &Ar, FNameEntry &Entry)
{
    if (Ar.Ver() < 64) {
        // Packages older than version 64 hold the name as bytes that end in 0.
        INT i;
        for (i = 0;; i++) {
            BYTE Char;
            Ar << Char;
            Entry.Name[i] = FromAnsi(Char);
            if (!Char)
                break;
        }
        Entry.Name[i] = 0;
    } else {
        FString Text(Entry.Name);
        Ar << Text;
        appStrcpy(Entry.Name, *Text.Left(NAME_SIZE - 1));
    }
    return Ar << Entry.Flags;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_NameEntry(FArchive &Ar, FNameEntry &Entry)
{
    Escape(&(Ar << Entry));
}
