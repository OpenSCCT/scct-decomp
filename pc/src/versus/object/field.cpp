// Work item 0131: Versus RVA 0x3be40-0x3bf4a (UObject/UField/UStruct metadata).
#include "../core/archive.h"
#include "../classes/object_globals.h"
#include "field.h"

extern UObject *GAutoRegister;  // 0x10c925b0

class UClass;

// 0x3be70: Super::Serialize, then SuperField and Next.
void UField::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << *(UObject **)&SuperField;
    Ar << *(UObject **)&Next;
}

// 0x3be40: what UObject::PostLoad does, then Bind.
class UnnamedObject_3be40 : public UObject
{
public:
    virtual void Slot22();
    virtual void Slot23();
    virtual void Bind();
void Slot8_3be40();
};

void UField::PostLoad()
{
    ObjectFlags |= RF_DebugPostLoad;
    if (ObjectFlags & RF_PerObjectLocalized)
        LoadLocalized();
    Bind();
}

class __declspec(novtable) UStruct : public UField
{
public:
    UField *Children;       // 0x30
    INT PropertiesSize;     // 0x34
    INT Unknown38;          // 0x38 (not set by the native constructor)
    INT Unknown3C;
    INT Unknown40;
    INT Unknown44;
    INT Unknown48;
    INT Unknown4C;
    INT Unknown50;
    INT Unknown54;
    INT Unknown58;
    INT Unknown5C;
    INT Unknown60;
    INT Unknown64;
};

class UClass : public UStruct
{
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

