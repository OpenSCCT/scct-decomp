// Work item 0256: RVA 0x602a0-0x6039d (LTCG-compiled object).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/stock_class_objects.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../object/property_base.h"
#include "../object/uclass.h"

// ---------------------------------------------------------------------------
// RVA 0x602a0: TObjectIterator-style advance (UE2 UnObjBas.h). The filter
// class (retail 0x10cbc930) is not identified, so names are neutral.
// Retail passes the iterator in EAX.

// Retail 0x10cbc930: the class object the iterator filters on.

inline int IsA(UObject *Obj, UClass *SomeBase)
{
    for (UClass *C = Obj->Class; C; C = (UClass *)C->SuperField)
        if (C == SomeBase)
            return 1;
    return 0;
}

struct UnnamedIterator_602a0
{
    TArray<UObject *> *Array;
    INT Index;
    UnnamedIterator_602a0 &operator++();
};

UnnamedIterator_602a0 &UnnamedIterator_602a0::operator++()
{
    while (++Index < Array->Num() &&
           (!(*Array)(Index) || !IsA((*Array)(Index), &UViewport_PrivateStaticClass)))
        ;
    return *this;
}

// ---------------------------------------------------------------------------
// RVA 0x602e0: equality of a fixed table of 16 entries, each holding up to
// 8 key/value pairs and a count; the table count is at +0x440. Neutral names.
struct UnnamedPair_602e0
{
    INT A;
    INT B;
};

struct UnnamedEntry_602e0
{
    UnnamedPair_602e0 Pairs[8];  // +0x00
    INT Num;                     // +0x40
    UBOOL operator==(const UnnamedEntry_602e0 &Other) const
    {
        if (Num != Other.Num)
            return 0;
        for (INT j = 0; j < Num; j++)
            if (Pairs[j].A != Other.Pairs[j].A || Pairs[j].B != Other.Pairs[j].B)
                return 0;
        return 1;
    }
};

struct UnnamedTable_602e0
{
    UnnamedEntry_602e0 Entries[16];  // +0x000
    INT Num;                         // +0x440
    UBOOL operator==(const UnnamedTable_602e0 &Other) const;
};

UBOOL UnnamedTable_602e0::operator==(const UnnamedTable_602e0 &Other) const
{
    if (Num != Other.Num)
        return 0;
    for (INT i = 0; i < Num; i++)
        if (!(Entries[i] == Other.Entries[i]))
            return 0;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_602a0(UnnamedIterator_602a0 *It)
{
    Escape(&UViewport_PrivateStaticClass);
    ++*It;
    Escape(It);
    ++*It;
    Escape(It);
    ++*It;
}
// Retail caller (0x5b878) walks a linked list of nodes and compares each
// node's table (at +4) with the argument.
struct UnnamedNode_602e0
{
    INT Kind;                    // +0x000
    UnnamedTable_602e0 Table;    // +0x004
    char unk_448[0x458 - 0x444];
    UnnamedNode_602e0 *Next;     // +0x45c
};
UnnamedNode_602e0 *Driver_602e0(UnnamedNode_602e0 *First, INT Kind, const UnnamedTable_602e0 &T)
{
    for (UnnamedNode_602e0 *N = First; N; N = N->Next)
        if (N->Kind == Kind && T == N->Table)
            return N;
    return 0;
}
// Retail callers (0x5b718..) construct these through UObject's placement new.
void *AllocProperty(unsigned int Size, UObject *Outer, FName Name, DWORD Flags);
inline void *operator new(unsigned int Size, UObject *Outer, FName Name, DWORD Flags)
{
    return AllocProperty(Size, Outer, Name, Flags);
}
