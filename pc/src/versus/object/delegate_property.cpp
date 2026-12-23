// Work item 0219: UDelegateProperty virtuals (RVA 0x54940-0x54c58).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/integer_types.h"
#include "../core/archive.h"

class UPackageMap;

template<class T> class TArray
{
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    T &operator()(INT i) { return Data[i]; }
};

#include "../core/name_table.h"
#include "object.h"


struct FScriptDelegate
{
    UObject *Object;
    FName FunctionName;
};

int appSprintf(TCHAR *Dest, const TCHAR *Fmt, ...);

class UDelegateProperty
{
public:
    virtual ~UDelegateProperty();
    BYTE unk_4[0x30 - 4];
    SWORD ArrayDim;      // 0x30
    SWORD ElementSize;   // 0x32

    void CleanupDestroyed(BYTE *Data);
    UBOOL Identical(const void *A, const void *B) const;
    void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
    UBOOL NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const;
    void ExportTextItem(TCHAR *ValueStr, BYTE *PropertyValue, BYTE *DefaultValue, INT PortFlags) const;
};

void UDelegateProperty::CleanupDestroyed(BYTE *Data)
{
    for (INT i = 0; i < ArrayDim; i++)
    {
        FScriptDelegate *D = (FScriptDelegate *)(Data + i * ElementSize);
        if (D->Object && D->Object->IsPendingKill())
        {
            D->Object = 0;
            D->FunctionName.Index = 0;
        }
    }
}

UBOOL UDelegateProperty::Identical(const void *A, const void *B) const
{
    FScriptDelegate *DA = (FScriptDelegate *)A;
    FScriptDelegate *DB = (FScriptDelegate *)B;
    if (!B)
        return DA->Object == 0;
    return DA->Object == DB->Object && DA->FunctionName.Index == DB->FunctionName.Index;
}

void UDelegateProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    Ar << ((FScriptDelegate *)Value)->Object << ((FScriptDelegate *)Value)->FunctionName;
}

UBOOL UDelegateProperty::NetSerializeItem(FArchive &Ar, UPackageMap *Map, void *Data) const
{
    Ar << ((FScriptDelegate *)Data)->Object << ((FScriptDelegate *)Data)->FunctionName;
    return 1;
}

void UDelegateProperty::ExportTextItem(TCHAR *ValueStr, BYTE *PropertyValue, BYTE *DefaultValue, INT PortFlags) const
{
    FScriptDelegate *D = (FScriptDelegate *)PropertyValue;
    appSprintf(ValueStr, L"%s.%s", D->Object->GetName(), *D->FunctionName);
}
