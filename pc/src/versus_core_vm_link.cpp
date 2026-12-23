// versus_core_vm_link.cpp -- what the script interpreter's natives call, linked in as context
//
// Never a unit of its own, only ltcg_context: the natives take the register conventions the link
// gives these bodies. They follow the recorded units versus-vd-158d0, versus-vd-404a0,
// versus-vd-141a0, versus-outputdevice-logf-event, versus-outputdevice-logf-text,
// versus-array-add-zeroed and versus-array-remove.
#include "versus_core_natives.h"
#include "versus_app_memzero.h"
#include "versus_malloc.h"
#include "versus_core_globals.h"

typedef char *va_list;
#define va_start(List, Last) (List = (va_list)&Last + sizeof(Last))

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Buffer, unsigned int Count,
                                                         const TCHAR *Format, va_list Args);
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
                                                       unsigned int Count);

extern UBOOL GNamesInitialized;
const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);

// ParseParam (versus-vd-121c0)
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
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

enum { NAME_Log = 588, NameFlag_Suppressed = 0x1000 };

void FOutputDevice::Logf(const TCHAR *Format, ...)
{
    if (!GNamesInitialized || !(FName_Names(NAME_Log)->Flags & NameFlag_Suppressed)) {
        TCHAR *Buffer = (TCHAR *)GMalloc->Malloc(0x10000, L"new");
        va_list Args;
        va_start(Args, Format);
        _vsnwprintf(Buffer, 0x8000, Format, Args);
        Serialize(Buffer, (EName)NAME_Log);
        GMalloc->Free(Buffer);
    }
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Flush();
}

void FOutputDevice::Logf(EName Event, const TCHAR *Format, ...)
{
    if (!GNamesInitialized || !(FName_Names(Event)->Flags & NameFlag_Suppressed)) {
        TCHAR *Buffer = (TCHAR *)GMalloc->Malloc(0x10000, L"new");
        va_list Args;
        va_start(Args, Format);
        _vsnwprintf(Buffer, 0x8000, Format, Args);
        Serialize(Buffer, Event);
        GMalloc->Free(Buffer);
    }
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Flush();
}

struct FFieldHashEntry {
    UObject *Field;
    INT      Next;
};

__declspec(noinline) UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash,
                                                        FName InName)
{
    for (;;) {
        if (Hash->HashCount) {
            FFieldHashEntry *Entry = &Hash->Entries[(Hash->HashCount - 1) & InName.GetIndex()];
            for (UObject *Field = Entry->Field; Field; Field = Entry->Field) {
                if (Field->Name == InName)
                    return Field;
                if (!Entry->Next)
                    break;
                Entry = &Hash->Entries[Entry->Next];
            }
        }
        UStruct *Super = (UStruct *)Struct->SuperField;
        if (!Super)
            return 0;
        Struct = Super;
        Hash = &Struct->FieldHash;
    }
}

enum { CLASS_IsAUProperty = 0x8000 };

class FPropertyIterator {
public:
    UStruct *Struct;
    UField  *Field;

    FPropertyIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0) { IterateToNext(); }
    operator UBOOL() { return Field != 0; }
    void operator++() { Field = Field->Next; IterateToNext(); }
    UProperty *operator->() { return (UProperty *)Field; }
    __declspec(noinline) void IterateToNext()
    {
        while (Struct) {
            while (Field) {
                if (Field->Class->ClassFlags & CLASS_IsAUProperty)
                    return;
                Field = Field->Next;
            }
            Struct = Struct->GetInheritanceSuper();
            if (Struct)
                Field = Struct->Children;
        }
    }
};

__declspec(noinline) UBOOL UStruct::StructCompare(const void *A, const void *B)
{
    for (FPropertyIterator It(this); It; ++It)
        for (INT i = 0; i < It->ArrayDim; i++) {
            INT Offset = It->Offset + i * It->ElementSize;
            if (!It->Identical((BYTE *)A + Offset, B ? (BYTE *)B + Offset : 0))
                return 0;
        }
    return 1;
}

extern TCHAR GStaticStrings[256][1024];
extern DWORD GStaticStringIndex;

__declspec(noinline) TCHAR *appFromAnsi(const ANSICHAR *Text, TCHAR *Buffer)
{
    if (!Text)
        return 0;
    TCHAR *UserBuffer = Buffer;
    if (!Buffer) {
        Buffer = GStaticStrings[GStaticStringIndex++ & 0xff];
        Buffer[0] = 0;
    }
    INT i;
    for (i = 0; (UserBuffer || i < 1023) && Text[i]; i++)
        Buffer[i] = (BYTE)Text[i];
    Buffer[i] = 0;
    return Buffer;
}

INT FArray::Add(INT Count, INT ElementSize)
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

INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

void FArray::Remove(INT Index, INT Count, INT ElementSize)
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
            } else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }
}

// Retail also calls these through the ordinary member convention.
INT (FArray::*GVmLinkAdd)(INT, INT) = &FArray::Add;
void (FArray::*GVmLinkRemove)(INT, INT, INT) = &FArray::Remove;

__declspec(noinline) UProperty *FindObjectProperty(UStruct *Struct, const TCHAR *Name)
{
    for (FPropertyIterator It(Struct); It; ++It)
        if (appStricmp(*It->Name, Name) == 0)
            return (UProperty *)It.Field;
    return 0;
}
