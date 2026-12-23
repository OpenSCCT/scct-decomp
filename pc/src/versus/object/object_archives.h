// object_archives.h -- the archives that the object system runs over objects to measure them
//
// Class names are invented from what the classes do. Offsets come from 0x15b50-0x18610.
#ifndef VERSUS_OBJECT_OBJECT_ARCHIVES_H
#define VERSUS_OBJECT_OBJECT_ARCHIVES_H

#include "../core/base.h"
#include "../core/archive.h"
#include "object.h"


class UClass;

class UClass : public UObject {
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
