// default_values.cpp -- the memory of a new object gets the default values of its class
#include "../core/compiled_out_check.h"
#include "class.h"
#include "field_iterator.h"
#include "property.h"

// UObject::InitProperties (0x3db740): copies Defaults, or the defaults of a class, behind the members of UObject and
// clears the rest. With KeepsOwn the properties that the program alone sets keep their values from the class of the
// object. Properties that own memory get copies of their own.
void UObject::InitProperties(BYTE *Data, INT DataCount, UClass *DefaultsClass, BYTE *Defaults, INT DefaultsCount,
                             UObject *DestObject, UBOOL KeepsOwn)
{
    INT Inited = sizeof(UObject);
    if (!Defaults && DefaultsClass && DefaultsClass->Defaults.Num()) {
        Defaults = (BYTE *)DefaultsClass->Defaults.Data;
        DefaultsCount = DefaultsClass->Defaults.Num();
    }
    if (Defaults) {
        appMemcpy(Data + Inited, Defaults + Inited, DefaultsCount - Inited);
        Inited = DefaultsCount;
    }
    if (Inited < DataCount)
        appMemzero(Data + Inited, DataCount - Inited);
    if (KeepsOwn && DestObject) {
        check(DefaultsClass);
        BYTE *ClassDefaults = (BYTE *)DefaultsClass->Defaults.Data;
        for (TFieldIterator<UProperty> It(DestObject->GetClass()); It; ++It)
            if (It->PropertyFlags & CPF_Transient)
                appMemcpy(Data + It->Offset, ClassDefaults + It->Offset, It->GetSize());
    }
    if (DefaultsClass && !(DefaultsClass->ClassFlags & ClassFlag_00004000)) {
        for (UProperty *P = DefaultsClass->ConstructorLink; P; P = P->ConstructorLinkNext) {
            if (P->Offset < DefaultsCount) {
                appMemzero(Data + P->Offset, P->GetSize());
                P->CopyCompleteValue(Data + P->Offset, Defaults + P->Offset,
                                     DestObject ? DestObject->GetOuter() : GObjTransientPkg);
            }
        }
    }
}
