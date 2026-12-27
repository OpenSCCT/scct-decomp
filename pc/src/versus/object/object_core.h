// object_core.h -- the engine core's object, field and property layouts
#ifndef VERSUS_OBJECT_OBJECT_CORE_H
#define VERSUS_OBJECT_OBJECT_CORE_H

#include "../core/misc.h"
#include "field.h"
#include "property_base.h"
#include "uclass.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);


class ULinkerLoad;

struct FObjectExport {
    INT unk_0[5];
    UObject *Object;
    INT unk_18;
};

class ULinker : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
INT unk_28[23];
    TArray<FObjectExport> ExportMap;
};

class ULinkerLoad : public ULinker {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
};

#endif
