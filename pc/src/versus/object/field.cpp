// Work item 0131: Versus RVA 0x3be40-0x3bf4a (UObject/UField/UStruct metadata).
#include "../core/archive.h"
#include "../classes/object_globals.h"
#include "field.h"
#include "uclass.h"

extern UObject *GAutoRegister;  // 0x10c925b0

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
