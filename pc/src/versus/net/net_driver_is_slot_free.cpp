// Work item 0227 (LTCG): RVA 0xef2c0 and 0xef330.
// Helpers over an owner object (reached from exec natives through
// Level->Game-like pointers) holding a TArray of per-player records (+0x2c)
// and an 8-entry slot list (+0x4fc); each record carries a key (+0x30) and
// its own 8-entry slot list (+0x49c0). UpdateSlot adds a value to a list
// (or removes it when bRemove); the callees at RVA 0xef3d0 and 0x10e9f0 are
// in this file too, kept out of line as in retail. A key object is Cast to
// a fixed class (retail 0x10cc6ce8) and asked a virtual question (vtable
// slot 0x140). The classes are not identified, so the names are neutral
// (UnnamedOwner_ef2c0 etc.). Retail compiled these with /GL: values arrive
// in EAX/EBX/ESI/EDI as the linker chose.
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/object.h"


class UClass;

class UClass : public UObject
{
public:
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual UBOOL Query140();
UClass *SuperClass;     // +0x28 (SuperField)
};

// The key's class: vtable slot 0x140 is the virtual question asked of it.
class UnnamedKey_ef2c0 : public UObject
{
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual UBOOL Query140();
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *C = Class; C; C = C->SuperClass)
        if (C == SomeBase)
            return 1;
    return 0;
}

template <class T> class TArray
{
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
};

// Retail 0x10cc6ce8: the class the key is cast to.
extern UClass UnnamedKeyClass_ef2c0_StaticClass;



inline UnnamedKey_ef2c0 *CastKey(UObject *Src)
{
    return Src && Src->IsA(&UnnamedKeyClass_ef2c0_StaticClass) ? (UnnamedKey_ef2c0 *)Src : 0;
}

struct UnnamedRecord_ef2c0
{
    char unk_0[0x30];
    UObject *Key;           // +0x30
    char unk_34[0x49c0 - 0x34];
    INT Slots[8];           // +0x49c0
    void UpdateSlot(INT Value, UBOOL bRemove);   // RVA 0x10e9f0
};

struct UnnamedOwner_ef2c0
{
    char unk_0[0x2c];
    TArray<UnnamedRecord_ef2c0 *> Records;   // +0x2c
    char unk_38[0x4fc - 0x38];
    INT Slots[8];           // +0x4fc
    void UpdateSlot(INT Value, UBOOL bRemove);   // RVA 0xef3d0
    void UpdateKeySlots(INT Value, UObject *Key, UBOOL bRemove);   // RVA 0xef2c0
    UBOOL IsSlotFree(UObject *Key, INT Value);   // RVA 0xef330
};

__declspec(noinline) void UnnamedRecord_ef2c0::UpdateSlot(INT Value, UBOOL bRemove)
{
    if (bRemove)
    {
        for (INT i = 0; i < 8; i++)
            if (Slots[i] == Value)
                Slots[i] = 0;
    }
    else
    {
        INT i;
        for (i = 0; i < 8; i++)
            if (Slots[i] == Value)
                break;
        if (i == 8)
        {
            for (i = 0; i < 8; i++)
                if (Slots[i] == 0)
                {
                    Slots[i] = Value;
                    break;
                }
        }
    }
}

__declspec(noinline) void UnnamedOwner_ef2c0::UpdateSlot(INT Value, UBOOL bRemove)
{
    if (bRemove)
    {
        for (INT i = 0; i < 8; i++)
            if (Slots[i] == Value)
                Slots[i] = 0;
    }
    else
    {
        INT i;
        for (i = 0; i < 8; i++)
            if (Slots[i] == Value)
                break;
        if (i == 8)
        {
            for (i = 0; i < 8; i++)
                if (Slots[i] == 0)
                {
                    Slots[i] = Value;
                    break;
                }
        }
    }
}

// RVA 0xef2c0: Value in EAX.
void UnnamedOwner_ef2c0::UpdateKeySlots(INT Value, UObject *Key, UBOOL bRemove)
{
    for (INT i = 0; i < Records.Num(); i++)
    {
        UnnamedRecord_ef2c0 *Record = Records(i);
        if (Record->Key == Key)
            Record->UpdateSlot(Value, bRemove);
    }
    if (CastKey(Key)->Query140())
        UpdateSlot(Value, bRemove);
}

// RVA 0xef330: Key in EBX.
UBOOL UnnamedOwner_ef2c0::IsSlotFree(UObject *Key, INT Value)
{
    for (INT i = 0; i < Records.Num(); i++)
    {
        UnnamedRecord_ef2c0 *Record = Records(i);
        if (Record->Key == Key)
            for (INT j = 0; j < 8; j++)
                if (Record->Slots[j] == Value)
                    return 0;
    }
    if (CastKey(Key)->Query140())
        for (INT j = 0; j < 8; j++)
            if (Slots[j] == Value)
                return 0;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ef2c0(UObject *Key, UnnamedOwner_ef2c0 *Owner, INT Value, UBOOL bRemove)
{
    Escape(&UnnamedKeyClass_ef2c0_StaticClass);
    if (Owner)
        Owner->UpdateKeySlots(Value, Key, bRemove);
}
INT Driver_ef330(UObject *Key, UnnamedOwner_ef2c0 *Owner, INT Value)
{
    Escape(&UnnamedKeyClass_ef2c0_StaticClass);
    INT r = Owner->IsSlotFree(Key, Value);
    Escape(Owner);
    return r + Owner->IsSlotFree(Key, Value);
}
