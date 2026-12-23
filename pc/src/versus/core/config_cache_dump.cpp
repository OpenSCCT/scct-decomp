// config_cache_dump.cpp -- FConfigCacheIni::Dump
// A Dump(FOutputDevice&) member that logs "Files map" and dumps the TMap at offset 4 (UE2
// TMapBase::Dump).

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "name.h"
#include "core_globals.h"
#include "output_device.h"

typedef char *va_list;

struct FLogFilter { INT unk_0[1]; DWORD Flags; };
struct FLogOwner { unsigned char unk_0[0x930]; FLogFilter *Filter; };
extern UBOOL GLogFilterActive;
extern FLogOwner *GLogOwner;
extern const TCHAR Text_LogFlushParam[];
const TCHAR *appStrfind(const TCHAR *Str, const TCHAR *Find);
typedef unsigned int size_t;

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Dest, size_t Count, const TCHAR *Fmt, va_list Args);
extern const TCHAR Text_Logf[]; // allocation tag

extern const TCHAR Text_TMapDump[];      // TMapBase::Dump header format
extern const TCHAR Text_TMapHashSlot[];  // TMapBase::Dump per-slot format

#pragma auto_inline(off)
// UE2 ParseParam.
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream)
    {
        while ((Start = appStrfind(Start + 1, Param)) != 0)
        {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}

// FOutputDevice::Logf.
void FOutputDevice::Logf(const TCHAR *Fmt, ...)
{
    if (!GLogFilterActive || !(GLogOwner->Filter->Flags & 0x1000))
    {
        TCHAR *Buffer = (TCHAR *)GMalloc->Malloc(0x10000, Text_Logf);
        _vsnwprintf(Buffer, 0x8000, Fmt, (va_list)&Fmt + sizeof(Fmt));
        Serialize(Buffer, NAME_Log);
        GMalloc->Free(Buffer);
    }
    if (!ParseParam(GCmdLine, Text_LogFlushParam))
        Flush();
}

void FOutputDevice::Log(const TCHAR *S)
{
    if (!GLogFilterActive || !(GLogOwner->Filter->Flags & 0x1000))
        Serialize(S, NAME_Log);
    if (!ParseParam(GCmdLine, Text_LogFlushParam))
        Flush();
}

struct FPairBase { INT HashNext; INT unk_4[11]; };

class TMapBase
{
public:
    FPairBase *Pairs;
    INT PairsNum;
    INT PairsMax;
    INT *Hash;
    INT HashCount;
    void Dump(FOutputDevice &Ar);
};

void TMapBase::Dump(FOutputDevice &Ar)
{
    Ar.Logf(Text_TMapDump, PairsNum, HashCount);
    for (INT i = 0; i < HashCount; i++)
    {
        INT c = 0;
        for (INT j = Hash[i]; j != -1; j = Pairs[j].HashNext)
            c++;
        Ar.Logf(Text_TMapHashSlot, i, c);
    }
}

class FConfigCacheIni
{
public:
    TMapBase FileMap;               // offset 4, after the vtable
    virtual void Dump(FOutputDevice &Ar);
};

// FConfigCacheIni::Dump
void FConfigCacheIni::Dump(FOutputDevice &Ar)
{
    Ar.Log(L"Files map:");
    FileMap.Dump(Ar);
}
#pragma auto_inline(on)

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_10c60(FConfigCacheIni *C, FOutputDevice *Ar, TMapBase *M, FOutputDevice *Ar2)
{
    FConfigCacheIni Local;   // references the vtable so the virtual is kept
    Escape(&Local);
    C->Dump(*Ar);
    M->Dump(*Ar2);
    Ar2->Log(L"Files map:");
}
