// versus_linker_construct_call_link.cpp -- the package linker's constructor, linked in as context
//
// Never a unit of its own: it gives the caller the constructor's link-time convention, the file
// name in ecx and everything else on the stack.

#include "versus_object_loading.h"

void __stdcall LinkerBaseConstruct(ULinkerLoad *Linker, UObject *InOuter, const TCHAR *Name);
void LinkerLoadTables(ULinkerLoad *Linker, INT Index, INT Count);

// ULinkerLoad::ULinkerLoad
// FAKEMATCH: the original is the constructor at 0x583f0, recorded from
// versus_linker_load_constructor.cpp. This stand-in only uses the arguments in the same order.
ULinkerLoad::ULinkerLoad(UObject *InOuter, const TCHAR *InFilename, DWORD InLoadFlags)
{
    LinkerBaseConstruct(this, InOuter, InFilename);
    INT *Table = (INT *)unk_90;
    Table[0] = InLoadFlags;
    for (INT i = 0; i < 16; i++)
        for (INT j = 0; j < 4; j++)
            LinkerLoadTables(this, Table[i] + j, InFilename[i]);
}
