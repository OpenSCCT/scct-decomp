// versus_level_actor_lists.h -- the lists in which a level sorts its actors by class
//
// Offsets come from the retail code at 0xf5080-0xf5500. The lists and the tests have no known
// names; those here are invented.
#ifndef VERSUS_LEVEL_ACTOR_LISTS_H
#define VERSUS_LEVEL_ACTOR_LISTS_H

typedef int            INT;
typedef unsigned long  DWORD;
typedef DWORD          UBOOL;
typedef unsigned char  BYTE;

class FArray {
public:
    INT Add(INT Count, INT ElementSize);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddItem(const T &Item);
};

// An array that belongs to an object.
template <class T> class TTransArray : public TArray<T> {
public:
    class UObject *Owner;
};

class UClass;

class UObject {
public:
    UBOOL IsA(const UClass *Base) const;

    void   *VTable;
    BYTE    unk_4[0x24 - 0x4];
    UClass *Class;
};

// A class is derived from another when its product divides by the other's prime.
class UClass : public UObject {
public:
    BYTE  unk_28[0x10c - 0x28];
    DWORD ClassPrime;               // +0x10c, name invented
    DWORD ClassProduct;             // +0x110, name invented
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    if (Base) {
        if (Class != Base)
            return Class->ClassProduct % Base->ClassPrime == 0;
        return 1;
    }
    return 0;
}

class AActor : public UObject {
public:
    BYTE  unk_28[0x2d1 - 0x28];
    BYTE  unk_2d1;
    BYTE  Physics;                  // +0x2d2
    BYTE  unk_2d3[0x2dd - 0x2d3];
    BYTE  unk_2dd;
    BYTE  unk_2de[0x2e8 - 0x2de];
    DWORD unk_2e8_0 : 11;
    DWORD unk_2e8_11 : 1;
    DWORD unk_2e8_12 : 5;
    DWORD unk_2e8_17 : 1;
    DWORD unk_2e8_18 : 14;
    DWORD unk_2ec_0 : 3;
    DWORD unk_2ec_3 : 1;
};

// The class of each list, at 0x10c9241c and up. Which classes they are is not known.
extern UClass *GListClass_9241c;
extern UClass *GListClass_92420;
extern UClass *GListClass_92424;
extern UClass *GListClass_92428;
extern UClass *GListClass_9242c;
extern UClass *GListClass_92430;
extern UClass *GListClass_92434;
extern UClass *GListClass_92438;

class ULevel : public UObject {
public:
    void SortActor(AActor *Actor);
    UBOOL NeedsNetwork(AActor *Actor);

    UBOOL IsFirstKind(AActor *Actor);
    UBOOL IsSecondKind(AActor *Actor);
    UBOOL IsKind_7c(AActor *Actor);
    UBOOL IsKind_8c(AActor *Actor);
    UBOOL IsKind_9c(AActor *Actor);
    UBOOL IsKind_ac(AActor *Actor);
    UBOOL IsKind_bc(AActor *Actor);
    UBOOL IsKind_cc(AActor *Actor);

    BYTE                  unk_28[0x2c - 0x28];
    TTransArray<AActor *> Actors;   // +0x2c
    TTransArray<AActor *> List_3c;
    TTransArray<AActor *> List_4c;
    TTransArray<AActor *> List_5c;
    TTransArray<AActor *> List_6c;
    TTransArray<AActor *> List_7c;
    TTransArray<AActor *> List_8c;
    TTransArray<AActor *> List_9c;
    TTransArray<AActor *> List_ac;
    TTransArray<AActor *> List_bc;
    TTransArray<AActor *> List_cc;
    TTransArray<AActor *> List_dc;
};

#endif
