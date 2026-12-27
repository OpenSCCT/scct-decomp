// static_import_object.cpp -- finds a factory for a file and lets it make an object

#include "../core/array_storage.h"
#include "../core/name.h"
#include "../core/feedback_context.h"
#include "../core/file_manager.h"
#include "object.h"
#include "../core/containers.h"
#include "../core/array_destroy_plain.h"
#include "../core/array_add_item.h"
#include "../core/misc.h"
#include "../core/core_globals.h"
#include "../core/name_table.h"
#include "uclass.h"
#include "uclass_defaults.h"
#include "struct_is_child_of.h"

// Retail keeps this one out of line, at 0x147e0.
extern template class TArray<BYTE>;
class ULevel;

// The byte array, whose destructor retail keeps out of line at 0xf250.

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count,
    unsigned int Size, int (__cdecl *Compare)(const void *A, const void *B));

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
UBOOL appLoadFileToString(FString &Result, const TCHAR *Filename,
                          FFileManager *FileManager = GFileManager);
UBOOL appLoadFileToArray(TArray<BYTE> &Result, const TCHAR *Filename,
                         FFileManager *FileManager = GFileManager);
const TCHAR *UnnamedStripPath_11ec0(const TCHAR *Str);
void __stdcall ParseParms(UObject *Object, const TCHAR *Parms);

inline UBOOL UObject::IsA(UClass *Base) const
{
    for (const UClass *Test = Class; Test; Test = Test->GetSuperClass())
        if (Test == Base)
            return 1;
    return 0;
}

inline UObject *ConstructObject(UClass *Type, UObject *Outer = UObject::GObjTransientPkg,
                                FName InName = NAME_None, DWORD Flags = 0, UObject *Template = 0,
                                FOutputDevice *Error = GError, UObject *SubobjectRoot = 0)
{
    UObject *Object = UObject::StaticAllocateObject(Type, Outer, InName, Flags, Template, Error, 0,
                                                    SubobjectRoot);
    if (Object)
        Type->ClassConstructor(Object);
    return Object;
}

// Walks the classes in the object table.
class FClassObjectIterator {
public:
    FClassObjectIterator() : Array(&UObject::GObjObjects), Index(-1) { ++*this; }
    FClassObjectIterator &operator++()
    {
        while (++Index < Array->Num()
               && (!(*Array)(Index) || !(*Array)(Index)->IsA(&UClass::PrivateStaticClass)))
            ;
        return *this;
    }
    UClass *operator*() { return (UClass *)(*Array)(Index); }
    UClass *operator->() { return (UClass *)(*Array)(Index); }
    operator UBOOL() { return Index < Array->Num(); }

    TArray<UObject *> *Array;
    INT Index;
};

// Core.Factory: 0x68 bytes, 25 virtual functions.
class UFactory : public UObject {
public:
     virtual void PostLoad(); virtual void Destroy();
     virtual void InitExecution(); virtual void ShutdownAfterError();
    virtual void PostEditChange();  
    virtual void Register(); virtual void LanguageChange(); 
    virtual UObject *FactoryCreateText(ULevel *InLevel, UClass *Class, UObject *InOuter,
        FName InName, DWORD InFlags, UObject *Context, const TCHAR *Type, const TCHAR *&Buffer,
        const TCHAR *BufferEnd, FFeedbackContext *Warn);
    virtual UObject *FactoryCreateBinary(UClass *Class, UObject *InOuter, FName InName,
        DWORD InFlags, UObject *Context, const TCHAR *Type, const BYTE *&Buffer,
        const BYTE *BufferEnd, FFeedbackContext *Warn);
    virtual UObject *FactoryCreateNew(UClass *Class, UObject *InOuter, FName InName, DWORD InFlags,
        UObject *Context, FFeedbackContext *Warn);

    static UClass PrivateStaticClass;

    UClass *SupportedClass;
    BYTE unk_2c[0x60 - 0x2c];
    DWORD bCreateNew : 1;           // makes an object without a file
    DWORD unk_60_1 : 2;
    DWORD bText : 1;                // reads its file as text
    INT AutoPriority;               // factories below zero are not tried on their own
};

// CompareFactories: the order in which StaticImportObject tries the factories.
INT __cdecl CompareFactories(const void *A, const void *B)
{
    return (*(UFactory **)A)->AutoPriority - (*(UFactory **)B)->AutoPriority;
}

// UObject::StaticImportObject
__declspec(noinline) UObject *StaticImportObject(ULevel *InLevel, UClass *Class, UObject *InOuter,
    FName Name, DWORD Flags, const TCHAR *Filename, UObject *Context, UFactory *InFactory,
    const TCHAR *Parms, FFeedbackContext *Warn)
{
    TArray<UFactory *> Factories;
    if (InFactory) {
        Factories.AddItem(InFactory);
    } else {
        for (FClassObjectIterator It; It; ++It) {
            if (It->IsChildOf(&UFactory::PrivateStaticClass)) {
                UFactory *Default = (UFactory *)It->GetDefaultObject();
                if (Class->IsChildOf(Default->SupportedClass) && Default->AutoPriority >= 0)
                    Factories.AddItem((UFactory *)ConstructObject(*It));
            }
        }
        qsort(&Factories(0), Factories.Num(), sizeof(UFactory *), CompareFactories);
    }

    for (INT i = 0; i < Factories.Num(); i++) {
        UFactory *Factory = Factories(i);
        UObject *Result = 0;
        if (Factory->bCreateNew) {
            if (appStricmp(Filename, L"") == 0) {
                ParseParms(Factory, Parms);
                Result = Factory->FactoryCreateNew(Class, InOuter, Name, Flags, 0, Warn);
            }
        } else if (appStricmp(Filename, L"") != 0) {
            if (Factory->bText) {
                FString Data;
                if (appLoadFileToString(Data, Filename)) {
                    const TCHAR *Text = *Data;
                    ParseParms(Factory, Parms);
                    Result = Factory->FactoryCreateText(InLevel, Class, InOuter, Name, Flags, 0,
                        UnnamedStripPath_11ec0(Filename), Text, Text + Data.Len(), Warn);
                }
            } else {
                TArray<BYTE> Data;
                if (appLoadFileToArray(Data, Filename)) {
                    Data(Data.Add()) = 0;
                    const BYTE *Bytes = &Data(0);
                    ParseParms(Factory, Parms);
                    Result = Factory->FactoryCreateBinary(Class, InOuter, Name, Flags, 0,
                        UnnamedStripPath_11ec0(Filename), Bytes, Bytes + Data.Num() - 1, Warn);
                }
            }
        }
        if (Result) {
            if (!InFactory)
                for (INT j = 0; j < Factories.Num(); j++)
                    delete Factories(j);
            return Result;
        }
    }

    if (!InFactory)
        for (INT j = 0; j < Factories.Num(); j++)
            delete Factories(j);
    Warn->Logf(L"Can't find file '%s' for import", Filename);
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
UObject *Driver_59c40(ULevel *Level, UClass *Class, UObject *Outer, FName Name, DWORD Flags,
    const TCHAR *Filename, UObject *Context, UFactory *Factory, const TCHAR *Parms,
    FFeedbackContext *Warn)
{
    Escape(new TArray<BYTE>[2]);
    return StaticImportObject(Level, Class, Outer, Name, Flags, Filename, Context, Factory, Parms,
                              Warn);
}

// Never a unit of its own. The bodies are those of versus-vd-121c0, versus-outputdevice-logf-text,
// versus-array-add and versus-array-remove. The link needs them to see which registers they take and that the array
// functions keep no pointer to the array.

// The link reads the functions below as context. Other sources record them.

typedef char *va_list;
#define va_start(List, Last) (List = (va_list)&Last + sizeof(Last))

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Buffer, unsigned int Count,
                                                         const TCHAR *Format, va_list Args);
const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);

// ParseParam (0x121c0)
__declspec(noinline) UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream) {
        while ((Start = appStrfind(Start + 1, Param)) != 0) {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}

// FOutputDevice::Logf (0x118d0)
__declspec(noinline) void FOutputDevice::Logf(const TCHAR *Format, ...)
{
    if (!FName::Initialized || !(FName::Names(NAME_Log)->Flags & RF_Suppress)) {
        TCHAR *Buffer = (TCHAR *)GMalloc->Malloc(0x10000, L"new");
        va_list Args;
        va_start(Args, Format);
        _vsnwprintf(Buffer, 0x8000, Format, Args);
        Serialize(Buffer, NAME_Log);
        GMalloc->Free(Buffer);
    }
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Flush();
}

// FArray::Add (0x44e0)
__declspec(noinline) INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// FArray::Remove (0x119c0)
__declspec(noinline) void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else {
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
            }
        }
    }
}

// Retail also calls both from objects built without link-time code generation, which holds them to
// the ordinary member convention. Taking their addresses has the same effect here.
INT (FArray::*GStaticImportAdd)(INT, INT) = &FArray::Add;
void (FArray::*GStaticImportRemove)(INT, INT, INT) = &FArray::Remove;
