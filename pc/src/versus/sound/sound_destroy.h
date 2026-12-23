// sound_destroy.h -- the classes USound::Destroy and its link context share
//
// The source file of the sounds is compiled without optimisation. Its frames keep the locals of
// every inline function they call, inlined or not, so the inline bodies below matter.
#ifndef VERSUS_SOUND_SOUND_DESTROY_H
#define VERSUS_SOUND_SOUND_DESTROY_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "../object/object.h"
#include "audio_subsystem.h"

class UClass;

// The access to an element, 0xac2d0. noinline keeps it a call, as in all of retail's unoptimised code.
template <> __declspec(noinline) inline UObject *&TArray<UObject *>::operator()(INT Index)
{
    return ((UObject **)Data)[Index];
}

// FAKEMATCH: the original is SubSounds(i). The frame of USound::Destroy shows an inline step between
// it and the function for arrays of objects, which both kinds of array share in retail.
template <class T> inline T &ElementOf(TArray<T> &Array, INT i)
{
    return (T &)((TArray<UObject *> &)Array)(i);
}

// FAKEMATCH: the original is SubSounds.Empty() and names no UnusedA and UnusedB. The frame of
// USound::Destroy holds two slots for them that nothing reads or writes, from an inline step that is
// not known. The indexing without effect stands for the destructor call a pointer does not need.
template <class T> __forceinline void EmptySounds(TArray<T> &Array)
{
    if (1)
        for (INT i = 0; i < Array.ArrayNum; i++) {
            INT UnusedA;
            INT UnusedB;
            ElementOf(Array, i);
        }
    Array.FArray::Empty(sizeof(T), 0);
}

// FAKEMATCH: the original is SubSoundWeights.Empty(), 0x1ef90. Retail links the copy another,
// optimised source file made of it. A function ahead of the unoptimised code stands in for that copy.
inline void EmptyWeights(TArray<FLOAT> &Array, INT Slack)
{
    INT UnusedA;
    INT UnusedB;
    for (INT i = 0; i < Array.ArrayNum; i++)
        ;
    Array.FArray::Empty(sizeof(FLOAT), Slack);
}

class UClass : public UObject {
public:
    UClass *SuperField; // 0x28
};

// UObject::IsA, 0x4bc0
inline UBOOL UObject::IsA(UClass *Base) const
{
    if (!Base)
        return 1;
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == Base)
            return 1;
    return 0;
}

class USound : public UObject {
public:
    virtual void Destroy();
    static UClass *StaticClass();

    DWORD            unk_28[14];
    DWORD            Flags;           // 0x60
    DWORD            unk_64[2];
    TArray<USound *> SubSounds;       // 0x6c
    TArray<FLOAT>    SubSoundWeights; // 0x78
};

TArray<UObject *> *GetObjectArray();
extern TArray<UObject *> GObjObjects;

// Takes the class name, the number of objects and the last index. Empty in this build.
void LogVisits(const TCHAR *Name, INT Num, INT Index);

// A place in the array of all objects.
class FObjectIteratorBase {
public:
    void Init(TArray<UObject *> *InObjects, INT InIndex);
    operator UBOOL();

    TArray<UObject *> *Objects;
    INT           Index;
};

// Visits every live object of a class.
template <class T> class TObjectIterator : public FObjectIteratorBase {
public:
    TObjectIterator()
    {
        TArray<UObject *> *AllObjects = GetObjectArray();
        Init(AllObjects, -1);
        ++*this;
    }
    ~TObjectIterator() { ReportVisits(); }
    void ReportVisits() { LogVisits(T::StaticClass()->GetName(), Objects->Num(), Index); }
    // FAKEMATCH: the original names no Unused. The frames of this function, 0xe5a40, and of its
    // callers hold a slot for it that nothing reads or writes.
    TObjectIterator &operator++()
    {
        UBOOL    bSkip;
        UObject *Unused;
        do {
            Index++;
            bSkip = Index < Objects->Num() &&
                    (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass()));
        } while (bSkip);
        return *this;
    }
    T *operator*() { return (T *)(*Objects)(Index); }
    T *operator->() { return (T *)(*Objects)(Index); }
};

void RemoveListedSound(USound *Sound);

#endif // VERSUS_SOUND_DESTROY_H
