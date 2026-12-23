// object_core.h -- the engine core's object, field and property layouts
#ifndef VERSUS_OBJECT_OBJECT_CORE_H
#define VERSUS_OBJECT_OBJECT_CORE_H

#include "../core/misc.h"
#include "field.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);


class UClass;
class ULinkerLoad;

class UProperty : public UField {
public:
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags);
    virtual void Virtual34();
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void DestroyValue(void *Dest);

    short ArrayDim;
    short ElementSize;
    DWORD PropertyFlags;
    INT unk_38;
    INT Offset;
    INT unk_40[2];
    UProperty *ConstructorLinkNext;
};

class UStruct : public UField {
public:
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
INT unk_30[13];
    UProperty *ConstructorLink;
};

class UClass : public UStruct {
public:
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
};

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
