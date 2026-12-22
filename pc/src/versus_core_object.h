// versus_core_object.h -- the engine core's object, field and property layouts
#ifndef VERSUS_CORE_OBJECT_H
#define VERSUS_CORE_OBJECT_H

#include "versus_core_misc.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);

enum {
    RF_TagExp = 0x10,
    RF_Destroyed = 0x800000,
    RF_Native = 0x4000000,
    RF_ErrorShutdown = 0x10000000,
    RF_DebugDestroy = 0x80000000
};

class UClass;
class UObject;
class ULinkerLoad;

class UObject {
public:
    virtual ~UObject();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Destroy();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Register();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();

    const TCHAR *GetName() const { return FName::Names(Name.Index)->Name; }
    UObject *GetOuter() const { return Outer; }
    UClass *GetClass() const { return Class; }
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;
    const TCHAR *GetFullName(TCHAR *Text = 0) const;
    void SetLinker(ULinkerLoad *Linker, INT LinkerIndex);
    UBOOL ConditionalDestroy();
    void ConditionalShutdownAfterError();
    static void StaticShutdownAfterError();

    static UBOOL GObjInitialized;
    static TArray<UObject *> GObjObjects;

    INT Index;
    UObject *HashNext;
    void *StateFrame;
    ULinkerLoad *_Linker;
    INT _LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;
};

class UField : public UObject {
public:
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();

    UField *SuperField;
    UField *Next;
};

class UProperty : public UField {
public:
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
    INT unk_30[13];
    UProperty *ConstructorLink;
};

class UClass : public UStruct {
public:
};

struct FObjectExport {
    INT unk_0[5];
    UObject *Object;
    INT unk_18;
};

class ULinker : public UObject {
public:
    INT unk_28[23];
    TArray<FObjectExport> ExportMap;
};

class ULinkerLoad : public ULinker {
};

#endif
