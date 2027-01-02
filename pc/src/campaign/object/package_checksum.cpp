// package_checksum.cpp -- one number for the versions of a package and of the packages it needs
#include "../menus/string_cleanup.h"
#include "class.h"
#include "linker_views.h"
#include "package.h"
#include "package_checksum.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../core/compiled_out_check.h"

// FTextChecksum::FTextChecksum: takes the shared table, or makes one. Nothing ever stores a table in SharedTable.
FTextChecksum::FTextChecksum() : Table(SharedTable), TableUsers(&SharedTableUsers)
{
    if (Table) {
        TableUsers = (INT *)&SharedTable;
        return;
    }
    Crc = 0xffffffff;
    SharedTableUsers = 0;
    Table = new DWORD[256];
    if (Table) {
        *TableUsers = 1;
        DWORD *Entry = Table;
        for (DWORD i = 0; i < 256; i++) {
            DWORD Value = i;
            for (INT Bit = 0; Bit < 8; Bit++) {
                if (Value & 1)
                    Value = (Value >> 1) ^ CRC32_POLYNOMIAL;
                else
                    Value >>= 1;
            }
            *Entry++ = Value;
        }
    }
}

// FTextChecksum::~FTextChecksum: the last user frees the table
FTextChecksum::~FTextChecksum()
{
    if (*TableUsers)
        (*TableUsers)--;
    if (*TableUsers == 0) {
        delete[] Table;
        Table = 0;
    }
}

// FTextChecksum::Calculate: the checksum of a text
DWORD FTextChecksum::Calculate(const TCHAR *Text, INT Length)
{
    if (!Length || !Table || !Text)
        return 0;
    DWORD Value = Crc = 0xffffffff;
    while (Length--)
        Value = Table[(*Text++ ^ Value) & 0xff] ^ (Value >> 8);
    Crc = Value;
    return ~Value;
}

// GetPackageChecksum: the checksum of the names and versions of a package and of what it imports from. The name is
// invented.
DWORD GetPackageChecksum(const TCHAR *Filename)
{
    FString Versions(L"");
    FTextChecksum Checksum;
    UObject::BeginLoad();
    ULinkerLoad *Linker = GetPackageLinker(0, Filename, LOAD_NoFail, 0, 0);
    UObject::EndLoad();
    check(Linker);

    TCHAR Line[1024];
    appSprintf(Line, L"%-40s \t v.%d", *Linker->Filename, *(INT *)&Linker->Summary.FileVersion & 0xffff);
    appSprintf(Line, L"%s%d", *Linker->Filename, *(INT *)&Linker->Summary.FileVersion & 0xffff);
    Versions += Line;
    for (INT i = 0; i < Linker->ImportMap.Num(); i++) {
        ULinkerLoad *Source = Linker->ImportMap(i).SourceLinker;
        appSprintf(Line, L"%-40s \t v.%d", *Source->Filename, *(INT *)&Source->Summary.FileVersion & 0xffff);
        Source = Linker->ImportMap(i).SourceLinker;
        appSprintf(Line, L"%s%d", *Source->Filename, *(INT *)&Source->Summary.FileVersion & 0xffff);
        Versions += Line;
    }
    Checksum.Calculate(*Versions, appStrlen(*Versions));
    return Checksum.GetChecksum();
}
