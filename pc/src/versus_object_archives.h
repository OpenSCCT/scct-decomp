// versus_object_archives.h -- the archives that the object system runs over objects to measure them
//
// Class names are invented from what the classes do. Offsets come from 0x15b50-0x18610.
#ifndef VERSUS_OBJECT_ARCHIVES_H
#define VERSUS_OBJECT_ARCHIVES_H

#include "versus_core_base.h"

enum { RF_Unvisited = 0x10 };       // set on every object before the reference walk; name invented

class UClass;
class FArchive;

class UObject {
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Serialize(FArchive &Ar);

    INT GetIndex() const { return Index; }
    const TCHAR *GetName() const { return FName::Names(Name.Index)->Name; }
    UObject *GetOuter() const { return Outer; }
    UClass *GetClass() const { return Class; }
    DWORD GetFlags() const { return ObjectFlags; }
    void ClearFlags(DWORD Flags) { ObjectFlags &= ~Flags; }
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;
    const TCHAR *GetFullName(TCHAR *Text = 0) const;

    INT Index;
    UObject *HashNext;
    void *StateFrame;
    void *_Linker;
    INT _LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;
};
class UClass : public UObject {
};

class FArchive {
public:
    virtual ~FArchive();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void CountBytes(DWORD InNum, DWORD InMax);
    virtual FArchive &operator<<(UObject *&Object);

    INT ArVer, ArNetVer, ArLicenseeVer;
    UBOOL ArIsLoading, ArIsSaving, ArIsTrans, ArIsPersistent;
    UBOOL ArForEdit, ArForClient, ArForServer;
    UBOOL ArIsError, ArIsCriticalError;
    INT ArContainsCode, unk_38, ArMaxSerializeSize;
};

// Adds up the memory an object holds.
class FObjectSizeArchive : public FArchive {
public:
    void CountBytes(DWORD InNum, DWORD InMax);

    DWORD Num;
    DWORD Max;
};

// Prints what an object refers to outside of its package.
class FDependencyArchive : public FArchive {
public:
    FArchive &operator<<(UObject *&Object);

    UBOOL bListed;
    FOutputDevice &Output;
    UObject *Package;
    UObject *Source;
    TArray<UObject *> &Excluded;
};

// Counts how often an object refers to another.
class FReferenceCountArchive : public FArchive {
public:
    FArchive &operator<<(UObject *&Object);

    UObject *Target;
    INT Count;
};

// How an object was first reached: the number of steps, and the object that refers to it.
struct FReferenceStep {
    FReferenceStep(INT InDepth, UObject *InReferencer) : Depth(InDepth), Referencer(InReferencer) {}

    INT Depth;
    UObject *Referencer;
};

inline DWORD GetTypeHash(const UObject *Object) { return Object ? Object->GetIndex() : 0; }

class FReferenceMap {
public:
    struct TPair {
        TPair(UObject *const &InKey, const FReferenceStep &InValue) : Key(InKey), Value(InValue) {}

        INT HashNext;
        UObject *Key;
        FReferenceStep Value;
    };

    void Rehash();
    FReferenceStep &Add(UObject *const &InKey, const FReferenceStep &InValue);
    FReferenceStep &Set(UObject *const &InKey, const FReferenceStep &InValue);
    FReferenceStep *Find(UObject *const &InKey);

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;
};

// Finds the shortest chain of references to every object.
class FReferenceArchive : public FArchive {
public:
    FArchive &operator<<(UObject *&InObject);

    FReferenceMap *Map;
    INT Depth;
    UObject *Referencer;
};

#endif
