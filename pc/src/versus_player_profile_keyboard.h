// versus_player_profile_keyboard.h -- what a keyboard configuration is read into and written from
#pragma once
#include "versus_player_profile_natives.h"

typedef unsigned int UINT;

extern "C" {
__declspec(dllimport) INT __stdcall MultiByteToWideChar(UINT CodePage, DWORD Flags,
    const ANSICHAR *Src, INT SrcLen, TCHAR *Dest, INT DestLen);
void *__cdecl _alloca(unsigned int Size);
}

// The count of wide characters an ANSI string converts to, terminator included.
inline INT winGetSizeUNICODE(const ANSICHAR *Text)
{
    return MultiByteToWideChar(0, 0, Text, -1, 0, 0);
}

// Converts an ANSI string into the given buffer.
inline TCHAR *winToUNICODE(TCHAR *Dest, const ANSICHAR *Text, INT Count)
{
    MultiByteToWideChar(0, 0, Text, -1, Dest, Count);
    return Dest;
}

#define appAlloca(size) ((size == 0) ? 0 : _alloca((size + 7) & ~7))
#define ANSI_TO_TCHAR(str) \
    winToUNICODE((TCHAR *)appAlloca(winGetSizeUNICODE(str) * sizeof(TCHAR)), str, \
                 winGetSizeUNICODE(str))

class FConfigCache {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03(); virtual void VirtualSlot04(); virtual void VirtualSlot05();
    virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void SetString(const TCHAR *Section, INT unk_1, const TCHAR *Key, const TCHAR *Value,
                           const TCHAR *Filename);      // +0x28
};
extern FConfigCache *GConfig;

enum EFindName { FNAME_Find, FNAME_Add };

// FAKEMATCH: the original is FName's own constructor (0x1ff70); this class only wraps it.
class FNameFromText : public FName {
public:
    FNameFromText(const TCHAR *Name, EFindName FindType);
};

// The class of an object that has a configuration file.
class UInputClass : public UStruct {
public:
    BYTE  unk_88[0x8];
    FName ConfigName;           // +0x90: the file the class reads its settings from, name inferred
};

// Engine.Input
class UInput : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34();                       // +0x88
    virtual void VirtualSlot35();                       // +0x8c

    void LoadConfig(DWORD Flags, UClass *InClass, const TCHAR *Filename);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

extern TArray<UObject *> GObjObjects;       // every live object

inline UBOOL IsA(UObject *Object, UClass *Base)
{
    for (UField *Class = Object->Class; Class; Class = Class->SuperField)
        if (Class == Base)
            return 1;
    return 0;
}

// Walks over every live object of a class.
class FObjectIterator {
public:
    ~FObjectIterator();

protected:
    FObjectIterator(INT InIndex) : Objects(&GObjObjects), Index(InIndex) {}

    TArray<UObject *> *Objects;
    INT                Index;
};

template <class T> class TObjectIterator : public FObjectIterator {
public:
    TObjectIterator();
    void operator++()
    {
        while (++Index < Objects->Num()
               && (!(*Objects)(Index) || !IsA((*Objects)(Index), T::StaticClass())))
            ;
    }
    operator UBOOL() { return Index < Objects->Num(); }
    T *operator*() { return (T *)(*Objects)(Index); }
    T *operator->() { return (T *)(*Objects)(Index); }
};
