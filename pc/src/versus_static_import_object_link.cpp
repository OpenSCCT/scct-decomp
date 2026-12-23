// versus_static_import_object_link.cpp -- what StaticImportObject calls, linked in as context
//
// Never a unit of its own. The bodies are those of versus-vd-121c0, versus-outputdevice-logf-text,
// versus-array-add and versus-array-remove. The link needs them to see which registers they take and that the array
// functions keep no pointer to the array.
#include "versus_core_misc.h"
#include "versus_core_globals.h"

typedef char *va_list;
#define va_start(List, Last) (List = (va_list)&Last + sizeof(Last))

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Buffer, unsigned int Count,
                                                         const TCHAR *Format, va_list Args);
extern UBOOL GNamesInitialized;
extern FNameEntry **FName_Names;
const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);

// ParseParam (0x121c0)
__declspec(noinline) UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream) {
        while ((Start = appStrfind(Start + 1, Param)) != 0) {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}

// FOutputDevice::Logf (0x118d0)
__declspec(noinline) void FOutputDevice::Logf(const TCHAR *Format, ...)
{
    if (!GNamesInitialized || !(FName_Names[NAME_Log]->Flags & RF_Suppress)) {
        TCHAR *Buffer = (TCHAR *)GMalloc->Malloc(0x10000, L"new");
        va_list Args;
        va_start(Args, Format);
        _vsnwprintf(Buffer, 0x8000, Format, Args);
        Serialize(Buffer, NAME_Log);
        GMalloc->Free(Buffer);
    }
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Flush();
}

// FArray::Add (0x44e0)
__declspec(noinline) INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// FArray::Remove (0x119c0)
__declspec(noinline) void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else {
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
            }
        }
    }
}

// Retail also calls both from objects built without link-time code generation, which holds them to
// the ordinary member convention. Taking their addresses has the same effect here.
INT (FArray::*GStaticImportAdd)(INT, INT) = &FArray::Add;
void (FArray::*GStaticImportRemove)(INT, INT, INT) = &FArray::Remove;
