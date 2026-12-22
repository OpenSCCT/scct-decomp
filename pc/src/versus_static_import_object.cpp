// versus_static_import_object.cpp -- finds a factory for a file and lets it make an object
#include "versus_array_storage.h"

class UObject;
class UClass;
class ULevel;

class FName {
public:
    INT Index;

    FName() {}
    FName(INT InIndex) : Index(InIndex) {}
};
enum { NAME_None = 0 };

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    INT AddItem(const T &Item)
    {
        INT Index = FArray::Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

// The byte array, whose destructor retail keeps out of line at 0xf250.
template <> class TArray<BYTE> : public FArray {
public:
    TArray() {}
    ~TArray();
    BYTE &operator()(INT i) { return ((BYTE *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    INT AddItem(const BYTE &Item)
    {
        INT Index = FArray::Add(1, sizeof(BYTE));
        (*this)(Index) = Item;
        return Index;
    }
};

class FString : public FArray {
public:
    FString() {}
    ~FString();
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event) = 0;
    void Logf(const TCHAR *Format, ...);
};
class FFeedbackContext : public FOutputDevice {};
class FFileManager;

extern FOutputDevice *GError;
extern FFileManager *GFileManager;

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

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual ~UObject();

    UBOOL IsA(const UClass *Base) const;

    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);

    static TArray<UObject *> GObjObjects;

    BYTE unk_4[0x24 - 0x4];
    UClass *Class;
};
extern UObject *GObjTransientPkg;

class UClass : public UObject {
public:
    UClass *GetSuperClass() const { return SuperField; }
    UBOOL IsChildOf(const UClass *Base) const
    {
        for (const UClass *Test = this; Test; Test = Test->GetSuperClass())
            if (Test == Base)
                return 1;
        return 0;
    }
    UObject *GetDefaultObject() { return (UObject *)&Defaults(0); }

    static UClass PrivateStaticClass;

    UClass *SuperField;
    BYTE unk_2c[0xac - 0x2c];
    TArray<BYTE> Defaults;          // the default object
    BYTE unk_b8[0x104 - 0xb8];
    void (*ClassConstructor)(void *);
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    for (const UClass *Test = Class; Test; Test = Test->GetSuperClass())
        if (Test == Base)
            return 1;
    return 0;
}

inline UObject *ConstructObject(UClass *Type, UObject *Outer = GObjTransientPkg,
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
    FClassObjectIterator() : Array(&UObject::GObjObjects), Index(-1) { First(); }
    // FAKEMATCH: the constructor calls operator++, 0x1f430. The executable keeps that one call out
    // of line and expands the one in the loop, which this compiler does only for two functions.
    FClassObjectIterator &First();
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

__declspec(noinline) FClassObjectIterator &FClassObjectIterator::First()
{
    while (++Index < Array->Num()
           && (!(*Array)(Index) || !(*Array)(Index)->IsA(&UClass::PrivateStaticClass)))
        ;
    return *this;
}

// Core.Factory: 0x68 bytes, 25 virtual functions.
class UFactory : public UObject {
public:
    virtual void VirtualSlot4(); virtual void VirtualSlot5(); virtual void VirtualSlot6();
    virtual void VirtualSlot7(); virtual void VirtualSlot8(); virtual void VirtualSlot9();
    virtual void VirtualSlot10(); virtual void VirtualSlot11(); virtual void VirtualSlot12();
    virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17(); virtual void VirtualSlot18();
    virtual void VirtualSlot19(); virtual void VirtualSlot20(); virtual void VirtualSlot21();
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

// The two empty names the executable compares the file name with. It keeps a copy for each use.
extern const TCHAR EmptyFilename_1[];
extern const TCHAR EmptyFilename_2[];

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
            if (appStricmp(Filename, EmptyFilename_1) == 0) {
                ParseParms(Factory, Parms);
                Result = Factory->FactoryCreateNew(Class, InOuter, Name, Flags, 0, Warn);
            }
        } else if (appStricmp(Filename, EmptyFilename_2) != 0) {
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
                    Data.AddItem(0);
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
UObject *Driver_59c40(ULevel *Level, UClass *Class, UObject *Outer, FName Name, DWORD Flags,
    const TCHAR *Filename, UObject *Context, UFactory *Factory, const TCHAR *Parms,
    FFeedbackContext *Warn)
{
    return StaticImportObject(Level, Class, Outer, Name, Flags, Filename, Context, Factory, Parms,
                              Warn);
}
