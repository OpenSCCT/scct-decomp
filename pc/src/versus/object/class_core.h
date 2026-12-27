// class_core.h -- classes, structures and their properties, as the core walks them
//
// Offsets and vtable slots come from the retail code at 0x165e0-0x18c00. Virtual functions are
// numbered where the retail code does not show what they do.
#ifndef VERSUS_OBJECT_CLASS_CORE_H
#define VERSUS_OBJECT_CLASS_CORE_H

#include "../core/base.h"
#include "field_iterator.h"
#include "field.h"
#include "property_types.h"
#include "uclass.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);

enum {
    CPF_Param = 0x80,
    CPF_OptionalParam = 0x10,
    CPF_ReturnParam = 0x400,
    CPF_Transient = 0x2000,
    CPF_Config = 0x4000,
    CPF_Localized = 0x8000,
    CPF_GlobalConfig = 0x40000
};
enum {
    CLASS_Config = 0x4,
    CLASS_PerObjectConfig = 0x400

};

class UFunction;
class ULinkerLoad;

inline UBOOL UObject::IsA(UClass *Base) const
{
    for (const UClass *Type = Class; Type; Type = Type->GetSuperClass())
        if (Type == Base)
            return 1;
    return 0;
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(T::StaticClass()) ? static_cast<T *>(Object) : 0;
}

const TCHAR *GetLocalizedPackageName(FName Name);
void LoadLocalizedProp(UProperty *Property, const TCHAR *IntName, const TCHAR *KeyName,
    FName Prefix, FName SectionName, BYTE *Data);
void LoadLocalizedStruct(UStruct *Struct, const TCHAR *IntName, FName Prefix, FName SectionName,
    FName KeyPrefix, BYTE *Data);

#endif
