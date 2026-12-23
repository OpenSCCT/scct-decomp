// gameservice.h -- UGameServiceSubsystem and the ubi.com client object it drives
//
// The virtual functions of UMatchmakingSubsystem are named after the natives of
// SBase.SXBoxLiveRef that call them, where the class's script order or its operands identify
// them; the names are invented otherwise. The client is in service/ubi_client.h.
#ifndef VERSUS_SERVICE_GAMESERVICE_H
#define VERSUS_SERVICE_GAMESERVICE_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/unknown.h"
#include "../core/exec.h"
#include "../core/archive.h"
#include "../core/name.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/array_empty.h"
#include "../core/array_insert.h"
#include "../core/array_add_item.h"
#include "../core/array_clear.h"
#include "../core/string_empty.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
    unsigned int Count);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
extern "C" _WORD __stdcall ntohs(_WORD Net);

struct FGuid;
struct FFrame;
class AGameReplicationInfo;
class APlayerReplicationInfo;
class ASObjective;
class USXBoxLiveRef;
class UFunction;

inline void *appMalloc(DWORD Count, const TCHAR *Tag) { return GMalloc->Malloc(Count, Tag); }
inline void *appRealloc(void *Original, DWORD Count, const TCHAR *Tag)
{
    return GMalloc->Realloc(Original, Count, Tag);
}

// The engine's names for the string routines of the C library
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
ANSICHAR *__cdecl appToAnsi(const TCHAR *Src, ANSICHAR *Dest);
TCHAR *__cdecl appFromAnsi(const ANSICHAR *Src, TCHAR *Dest);
DOUBLE __cdecl appSeconds();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Fmt, ...);

template<class T> inline void TArray<T>::Remove(INT Index, INT Count)
{
    FArray::Remove(Index, Count, sizeof(T));
}

// Destroys the elements and keeps the storage.
template<class T> void ResetArray(TArray<T> &Array)
{
    for (INT i = 0; i < Array.ArrayNum; i++)
        Array(i).~T();
    Array.ArrayNum = 0;
}

#include "ubi_client.h"
#include "gameservice_subsystem.h"

// The services the client is logged on to; FUbiClient::Services.
enum {
    CONNECTED_CdKey = 0x1,
    SERVICE_Lobbies     = 0x2,
    SERVICE_Friends     = 0x4,
    SERVICE_Ladders     = 0x8,
    SERVICE_Algorithms  = 0x10
};

#endif // VERSUS_GAMESERVICE_H
