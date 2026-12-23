// versus_exporter.cpp -- UExporter: finds the exporter of an object and writes the object with it
#include "versus_array_storage.h"
#include "versus_core_globals.h"

class UObject;
class UClass;

class FName {
public:
    INT Index;

    FName() {}
    FName(INT InIndex) : Index(InIndex) {}
    const TCHAR *operator*() const;
};
enum { NAME_None = 0 };

// One entry of the global name table; each is allocated to fit its text.
struct FNameEntry {
    INT   Index;
    DWORD Flags;
    BYTE  unk_8[0x4];
    TCHAR Name[1];
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    INT Add()
    {
        INT Index = ArrayNum;
        if (++ArrayNum > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            Realloc(sizeof(T));
        }
        return Index;
    }
};

extern TArray<FNameEntry *> FName_Names;    // the global name table

inline const TCHAR *FName::operator*() const { return FName_Names(Index)->Name; }

class FString : public TArray<TCHAR> {
public:
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event) = 0;
    virtual void Flush();
    void Logf(const TCHAR *Format, ...);
};

typedef char *va_list;
#define va_start(List, Last) (List = (va_list)&Last + sizeof(Last))

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Buffer, unsigned int Count,
                                                         const TCHAR *Format, va_list Args);
extern UBOOL GNamesInitialized;
const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);

// ParseParam (0x121c0), here for the same reason as Logf.
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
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

enum { NAME_Log = 588, NameFlag_Suppressed = 0x1000 };

// FOutputDevice::Logf (0x118d0), defined here so that the link gives it the convention of the
// executable. It is compared on its own elsewhere.
void FOutputDevice::Logf(const TCHAR *Format, ...)
{
    if (!GNamesInitialized || !(FName_Names(NAME_Log)->Flags & NameFlag_Suppressed)) {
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

extern FOutputDevice *GWarn;
extern FOutputDevice *GError;

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual ~UObject();

    UClass *GetClass() const { return Class; }
    const FName &GetFName() const { return Name; }
    DWORD GetIndex() const { return Index; }
    inline UBOOL IsA(const UClass *Base) const;
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;
    const TCHAR *GetFullName(TCHAR *Text = 0) const;

    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD Flags, UObject *Template, FOutputDevice *Error,
                                         INT unk_param_7, UObject *SubobjectRoot);

    static TArray<UObject *> GObjObjects;

    INT     Index;
    BYTE    unk_8[0x20 - 0x8];
    FName   Name;                   // +0x20
    UClass *Class;                  // +0x24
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

    UClass      *SuperField;                    // +0x28
    BYTE         unk_2c[0xac - 0x2c];
    TArray<BYTE> Defaults;                      // +0xac: the default object
    BYTE         unk_b8[0x104 - 0xb8];
    void       (*ClassConstructor)(void *);     // +0x104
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
    // FAKEMATCH: the constructor calls operator++. The executable keeps that one call out of line
    // and expands the one in the loop, which this compiler does only for two functions.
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
    INT                Index;
};

__declspec(noinline) FClassObjectIterator &FClassObjectIterator::First()
{
    while (++Index < Array->Num()
           && (!(*Array)(Index) || !(*Array)(Index)->IsA(&UClass::PrivateStaticClass)))
        ;
    return *this;
}

inline DWORD GetTypeHash(const UObject *Object) { return Object ? Object->GetIndex() : 0; }

inline void *operator new(unsigned int, FArray *Place, INT Index, INT Size)
{
    return (BYTE *)Place->Data + Index * Size;
}

template <class TK, class TI> class TMapBase {
public:
    struct TPair {
        INT HashNext;
        TK  Key;
        TI  Value;

        TPair(const TK &InKey, const TI &InValue) : Key(InKey), Value(InValue) {}
    };

    __declspec(noinline) TMapBase() : Hash(0), HashCount(8) { Rehash(); }
    ~TMapBase()
    {
        if (Hash)
            GMalloc->Free(Hash);
        Hash = 0;
        HashCount = 0;
    }
    __declspec(noinline) void Rehash()
    {
        INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
        INT i;
        for (i = 0; i < HashCount; i++)
            NewHash[i] = -1;
        for (i = 0; i < Pairs.Num(); i++) {
            TPair &Pair = Pairs(i);
            INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
            Pair.HashNext = NewHash[iHash];
            NewHash[iHash] = i;
        }
        if (Hash)
            GMalloc->Free(Hash);
        Hash = NewHash;
    }
    __declspec(noinline) TI &Add(const TK &InKey, const TI &InValue)
    {
        INT Index = Pairs.Add();
        TPair &Pair = *new (&Pairs, Index, sizeof(TPair)) TPair(InKey, InValue);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = Hash[iHash];
        Hash[iHash] = Pairs.Num() - 1;
        if (HashCount * 2 + 8 < Pairs.Num()) {
            HashCount *= 2;
            Rehash();
        }
        return Pair.Value;
    }
    TI &Set(const TK &InKey, const TI &InValue)
    {
        for (INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)]; i != -1;) {
            TPair &Pair = Pairs(i);
            if (Pair.Key == InKey) {
                Pair.Value = InValue;
                return Pair.Value;
            }
            i = Pair.HashNext;
        }
        return Add(InKey, InValue);
    }
    TI *Find(const TK &Key)
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }

    TArray<TPair> Pairs;
    INT          *Hash;
    INT           HashCount;
};

class UExporter : public UObject {
public:
    virtual void VirtualSlot4(); virtual void VirtualSlot5(); virtual void VirtualSlot6();
    virtual void VirtualSlot7(); virtual void VirtualSlot8(); virtual void VirtualSlot9();
    virtual void VirtualSlot10(); virtual void VirtualSlot11(); virtual void VirtualSlot12();
    virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17(); virtual void VirtualSlot18();
    virtual void VirtualSlot19(); virtual void VirtualSlot20(); virtual void VirtualSlot21();
    virtual UBOOL ExportText(UObject *Object, const TCHAR *Type, FOutputDevice &Out,
                             FOutputDevice *Warn);     // +0x58

    static UExporter *FindExporter(UObject *Object, const TCHAR *FileType);
    static void ExportToOutputDevice(UObject *Object, UExporter *InExporter, FOutputDevice &Out,
                                     const TCHAR *FileType, INT Indent);

    static UClass PrivateStaticClass;

    UClass         *SupportedClass;     // +0x28: the class whose objects it writes
    TArray<FString> FormatExtension;    // +0x2c: file types it writes; "*" stands for all
    INT             TextIndent;         // +0x38
};

// UExporter::FindExporter
__declspec(noinline) UExporter *UExporter::FindExporter(UObject *Object, const TCHAR *FileType)
{
    TMapBase<UClass *, UClass *> Exporters;
    for (FClassObjectIterator It; It; ++It) {
        if (It->IsChildOf(&PrivateStaticClass)) {
            UExporter *Default = (UExporter *)It->GetDefaultObject();
            if (Default->SupportedClass && Object->IsA(Default->SupportedClass)) {
                for (INT i = 0; i < Default->FormatExtension.Num(); i++)
                    if (appStricmp(*Default->FormatExtension(i), FileType) == 0
                        || appStricmp(*Default->FormatExtension(i), L"*") == 0)
                        Exporters.Set(Default->SupportedClass, *It);
            }
        }
    }

    for (UClass *Class = Object->GetClass(); Class; Class = Class->GetSuperClass()) {
        UClass **Exporter = Exporters.Find(Class);
        if (Exporter)
            return (UExporter *)ConstructObject(*Exporter);
    }
    return 0;
}

extern TCHAR PathResult[];      // the text GetPathName and GetFullName return; name invented

// UExporter::ExportToOutputDevice
__declspec(noinline) void UExporter::ExportToOutputDevice(UObject *Object, UExporter *InExporter,
                                                          FOutputDevice &Out,
                                                          const TCHAR *FileType, INT Indent)
{
    UExporter *Exporter = InExporter;
    if (!Exporter) {
        Exporter = FindExporter(Object, FileType);
        if (!Exporter) {
            TCHAR *Result = PathResult;
            if (Object) {
                appSprintf(Result, L"%s ", *Object->GetClass()->GetFName());
                Object->GetPathName(0, Result + appStrlen(Result));
            } else {
                appStrcpy(Result, L"None");
            }
            GWarn->Logf(L"No %s exporter found for %s", FileType, Result);
            return;
        }
    }
    INT SavedIndent = Exporter->TextIndent;
    Exporter->TextIndent = Indent;
    Exporter->ExportText(Object, FileType, Out, GWarn);
    Exporter->TextIndent = SavedIndent;
    if (!InExporter)
        delete Exporter;
}

// Scaffolding for the link, not part of the unit.
void Driver_Exporter(UObject *Object, UExporter *Exporter, FOutputDevice &Out, INT Indent)
{
    UExporter::ExportToOutputDevice(Object, Exporter, Out, L"T3D", Indent);
    UExporter::ExportToOutputDevice(Object, 0, Out, L"TXT", Indent + 1);
}
