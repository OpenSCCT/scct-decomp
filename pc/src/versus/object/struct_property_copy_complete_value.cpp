// Work item 0232: Versus RVA 0x57560, UStructProperty vtable slot 35.
// UE2 UStructProperty::CopyCompleteValue: copies each member property of the struct.
// Layouts as in published item 0098/0118 (UStructProperty::Struct at +0x58,
// UProperty::Offset at +0x3c, UProperty::CopyCompleteValue at vtable +0x90).

#include "../build.h"
#include "../../unreal_types.h"
#include "field_iterator.h"
#include "field.h"


class UClass;
class UStruct;
class UStruct : public UField
{
public:
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
UField *Children;       // +0x30
    UStruct *GetInheritanceSuper();
};
class UClass : public UStruct
{
public:
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
BYTE unk_34[0x88 - 0x34];
    DWORD ClassFlags;       // +0x88
};

class UProperty : public UField
{
public:
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
BYTE unk_30[0x3c - 0x30];
    INT Offset;             // +0x3c
    // vtable +0x90 (slot 36)
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *Obj);
};

class UStructProperty : public UProperty
{
public:
    BYTE unk_40[0x58 - 0x40];
    UStruct *Struct;        // +0x58
    UStructProperty() {}
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *Obj);
};

// RVA 0x1f850, bound separately (published with item 0098).
template <class T, DWORD ClassFlag>
void TFieldIterator<T, ClassFlag>::IterateToNext()
{
    while (Struct) {
        while (Field) {
            if (Field->Class->ClassFlags & ClassFlag)
                return;
            Field = Field->Next;
        }
        Struct = Struct->GetInheritanceSuper();
        if (Struct)
            Field = Struct->Children;
    }
}

void UStructProperty::CopyCompleteValue(void *Dest, void *Src, UObject *Obj)
{
    for (TFieldIterator<UProperty, CLASS_IsAUProperty> It(Struct); It; ++It)
        It->CopyCompleteValue((BYTE *)Dest + It->Offset, (BYTE *)Src + It->Offset, Obj);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_57560(void *D, void *S, UObject *O)
{
    UStructProperty *P = new UStructProperty;
    Escape(P);
    P->CopyCompleteValue(D, S, O);
}
