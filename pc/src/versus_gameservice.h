// versus_gameservice.h -- UGameServiceSubsystem and the ubi.com client object it drives
//
// The virtual functions of UMatchmakingSubsystem are named after the natives of
// SBase.SXBoxLiveRef that call them, where the class's script order or its operands identify
// them; the names are invented otherwise. The client is in versus_ubi_client.h.
#ifndef VERSUS_GAMESERVICE_H
#define VERSUS_GAMESERVICE_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"
#include "versus_core_unknown.h"
#include "versus_core_exec.h"
#include "versus_core_archive.h"
#include "versus_core_names.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned int Count);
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

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (ArrayMax)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"Farray::protectedcstor");
        else
            Data = 0;
    }
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
    }
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count);
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack)
    {
        ArrayNum = 0;
        if (Slack) {
            if (ArrayMax != Slack) {
                ArrayMax = Slack;
                if (!Data)
                    Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
                else
                    Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
            }
        } else if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(INT InNum) : FArray(InNum, sizeof(T)) {}
    ~TArray();

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    void Insert(INT Index, INT Count = 1) { FArray::Insert(Index, Count, sizeof(T)); }
    void InsertItem(INT Index, const T &Item)
    {
        FArray::Insert(Index, 1, sizeof(T));
        (*this)(Index) = Item;
    }
    void Remove(INT Index, INT Count = 1);
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void Reset();
    INT AddItem(const T &Item)
    {
        INT Index = FArray::Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
    void Empty(INT Slack = 0) { FArray::Empty(sizeof(T), Slack); }
};

template<class T> inline void TArray<T>::Remove(INT Index, INT Count)
{
    FArray::Remove(Index, Count, sizeof(T));
}

// Destroys the elements and keeps the storage.
template<class T> void TArray<T>::Reset()
{
    for (INT i = 0; i < ArrayNum; i++)
        (*this)(i).~T();
    ArrayNum = 0;
}

// A dynamic string: an array of TCHAR that includes the terminating zero.
class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    FString(const ANSICHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    UBOOL operator!=(const FString &Other) const;
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
    void Empty() { FArray::Empty(sizeof(TCHAR), 0); }
};

#include "versus_ubi_client.h"
#include "versus_gameservice_subsystem.h"

// The services the client is logged on to; FUbiClient::Services.
enum {
    CONNECTED_CdKey = 0x1,
    CONNECTED_2     = 0x2,
    CONNECTED_4     = 0x4,
    CONNECTED_8     = 0x8,
    CONNECTED_10    = 0x10
};

#endif // VERSUS_GAMESERVICE_H
