// Work item 0198: Versus RVA 0xe4b20 (USound::Serialize).
// Compiled without optimisation (#pragma optimize("", off)) inside the LTCG link,
// so USound::Serialize keeps an unoptimised frame while calling LTCG-linked helpers
// with custom register calling conventions.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../core/name.h"
#include "../classes/object_globals.h"
#include "../core/core_globals.h"
#include "field.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"
#include "../core/array_clear.h"
#include "../core/array_destroy.h"
// The string has nothing of its own to free: ~TArray does it.
inline FString::~FString() {}

enum { LOAD_NoWarn = 0x0002, LOAD_Quiet = 0x2000 };

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *, TCHAR);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

inline INT appStrlen(const TCHAR *S) { return (INT)wcslen(S); }
inline TCHAR appToUpper(TCHAR c) { return (c < 'a' || c > 'z') ? c : (TCHAR)(c + 'A' - 'a'); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

class UClass;
class UPackageMap;

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

template<class T> inline FArchive &operator<<(FArchive &Ar, TArray<T> &A)
{
    Ar.CountBytes(A.ArrayNum * sizeof(T), A.ArrayMax * sizeof(T));
    if (sizeof(T) == 1)
    {
        Ar << AR_INDEX(A.ArrayNum);
        if (Ar.IsLoading())
        {
            A.ArrayMax = A.ArrayNum;
            if (!A.Data)
            {
                if (A.ArrayNum)
                    A.Data = GMalloc->Malloc(A.ArrayNum, L"FArray");
            }
            else if (A.ArrayNum)
            {
                A.Realloc(1);
            }
            else
            {
                A.ArrayNum = A.ArrayMax = 0;
                GMalloc->Free(A.Data);
                A.Data = 0;
                return Ar;
            }
        }
        Ar.Serialize(A.Data, A.ArrayNum);
    }
    else if (Ar.IsLoading())
    {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
        {
            A.Add(1);
            Ar << A(i);
        }
    }
    else
    {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

// RVA 0x1ea40: FCompactIndex serializer (Ar in ESI, &I in EDI).
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.IsSaving())
    {
        Ar.Serialize(&I.Value, sizeof(I.Value));
        return Ar;
    }
    INT Original = I.Value;
    DWORD V = Original >= 0 ? Original : -Original;
    BYTE B0 = (BYTE)((Original >= 0 ? 0 : 0x80) + (V < 0x40 ? V : ((V & 0x3f) + 0x40)));
    I.Value = 0;
    Ar.Serialize(&B0, 1);
    if (B0 & 0x40)
    {
        V >>= 6;
        BYTE B1 = (BYTE)(V < 0x80 ? V : ((V & 0x7f) + 0x80));
        Ar.Serialize(&B1, 1);
        if (B1 & 0x80)
        {
            V >>= 7;
            BYTE B2 = (BYTE)(V < 0x80 ? V : ((V & 0x7f) + 0x80));
            Ar.Serialize(&B2, 1);
            if (B2 & 0x80)
            {
                V >>= 7;
                BYTE B3 = (BYTE)(V < 0x80 ? V : ((V & 0x7f) + 0x80));
                Ar.Serialize(&B3, 1);
                if (B3 & 0x80)
                {
                    V >>= 7;
                    BYTE B4 = (BYTE)V;
                    Ar.Serialize(&B4, 1);
                    I.Value = B4;
                }
                I.Value = (I.Value << 7) + (B3 & 0x7f);
            }
            I.Value = (I.Value << 7) + (B2 & 0x7f);
        }
        I.Value = (I.Value << 7) + (B1 & 0x7f);
    }
    I.Value = (I.Value << 6) + (B0 & 0x3f);
    if (B0 & 0x80)
        I.Value = -I.Value;
    return Ar;
}

#include "../core/name_table.h"
#include "../core/lazy_array.h"
#include "../sound/sound.h"

template<> __forceinline INT TArray<USound *>::Add(INT Count)
{
    return FArray::Add(Count, sizeof(USound *));
}

__declspec(noinline) DWORD appStrihash(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data)
    {
        TCHAR Ch = appToUpper(*Data++);
        BYTE B = (BYTE)Ch;
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
        B = (BYTE)(Ch >> 8);
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
    }
    return Hash;
}

__declspec(noinline) FNameEntry *AllocateNameEntry(const TCHAR *Name, DWORD Index, DWORD Flags, FNameEntry *HashNext)
{
    FNameEntry *NameEntry = (FNameEntry *)GMalloc->Malloc(sizeof(FNameEntry) + wcslen(Name) * sizeof(TCHAR), (const TCHAR *)L"NameEntry");
    NameEntry->Index = Index;
    NameEntry->Flags = Flags;
    NameEntry->HashNext = HashNext;
    wcscpy(NameEntry->Name, Name);
    return NameEntry;
}

__declspec(noinline) FName::FName(const TCHAR *Name, EFindName FindType)
{
    if (!Name[0])
    {
        Index = NAME_None;
        return;
    }
    INT iHash = appStrihash(Name) & 4095;
    for (FNameEntry *Hash = NameHash[iHash]; Hash; Hash = Hash->HashNext)
    {
        if (appStricmp(Name, Hash->Name) == 0)
        {
            Index = Hash->Index;
            if (FindType == FNAME_Intrinsic)
                Names(Index)->Flags |= RF_Native;
            return;
        }
    }
    if (FindType == FNAME_Find)
    {
        Index = NAME_None;
        return;
    }
    if (Available.Num())
    {
        Index = Available(Available.Num() - 1);
        Available.Remove(Available.Num() - 1);
    }
    else
    {
        Index = Names.Add();
    }
    Names(Index) = NameHash[iHash] = AllocateNameEntry(Name, Index, 0, NameHash[iHash]);
    if (FindType == FNAME_Intrinsic)
        Names(Index)->Flags |= RF_Native;
}

// Out of line in Core (RVA 0x11b80); defined here for its LTCG convention (Ar in EAX, A in EBX).
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FString &A)
{
    Ar.CountBytes(A.ArrayNum * sizeof(TCHAR), A.ArrayMax * sizeof(TCHAR));
    INT SaveNum = A.ArrayNum;
    if (SaveNum)
    {
        for (const TCHAR *P = (const TCHAR *)A.Data; *P; P++)
        {
            if (*P > 0xff)
            {
                SaveNum = -SaveNum;
                break;
            }
        }
    }
    Ar << AR_INDEX(SaveNum);
    if (Ar.IsLoading())
    {
        if (Ar.MaxTextLength && (SaveNum < 0 ? -SaveNum : SaveNum) > Ar.MaxTextLength)
        {
            Ar.ArIsError = 1;
            Ar.ArIsCriticalError = 1;
            return Ar;
        }
        if (SaveNum < 0)
            Ar.Serialize(A.Data, -SaveNum * sizeof(TCHAR));
        else if (SaveNum > 0)
            Ar.Serialize(A.Data, SaveNum);
    }
    else
    {
        if (SaveNum < 0)
            Ar.Serialize(A.Data, -SaveNum * sizeof(TCHAR));
        else if (SaveNum > 0)
            Ar.Serialize(A.Data, SaveNum);
    }
    return Ar;
}

template<class T> inline FArchive &operator<<(FArchive &Ar, TLazyArray<T> &This)
{
    if (Ar.IsLoading())
    {
        INT SeekPos = 0;
        if (Ar.Ver() <= 61)
        {
            INT SkipCount = 0;
            Ar.AttachLazyLoader(&This);
            Ar << AR_INDEX(SkipCount);
            Ar.Tell();
        }
        else if (Ar.Ver() >= 0xaf)
        {
            INT Dummy;
            Ar << Dummy;
            Ar << (TArray<T> &)This;
        }
        else
        {
            Ar << SeekPos;
            if (GLazyLoadFlags & 8)
                Ar << (TArray<T> &)This;
            else
                Ar.AttachLazyLoader(&This);
            if (!GLazyLoadEnabled)
                This.Load();
            Ar.Seek(SeekPos);
        }
    }
    else if (Ar.IsSaving() && Ar.Ver() > 61)
    {
        if (Ar.Ver() >= 0xaf)
        {
            INT Dummy = 0;
            Ar << Dummy;
            Ar << (TArray<T> &)This;
        }
        else
        {
            INT SkipPos = Ar.Tell();
            Ar << SkipPos;
            Ar << (TArray<T> &)This;
            INT EndPos = Ar.Tell();
            Ar.Seek(SkipPos);
            Ar << EndPos;
            Ar.Seek(EndPos);
        }
    }
    else
    {
        Ar << (TArray<T> &)This;
    }
    return Ar;
}

class UClass;

class UStruct : public UField {};
class UClass : public UStruct {};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase)
        return 1;
    for (UClass *TempClass = Class; TempClass; TempClass = (UClass *)TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

__declspec(noinline) UBOOL UObject::IsIn(UObject *SomeOuter) const
{
    for (UObject *It = Outer; It; It = It->Outer)
        if (It == SomeOuter)
            return 1;
    return SomeOuter == 0;
}

#define ANY_PACKAGE ((UObject *)-1)

extern UClass PackageClass_ResolveName;
// RVA 0x1ab80 (approximation for LTCG analysis, as in object/object_lookup.cpp).
UBOOL UObject::ResolveName(UObject *&InPackage, const TCHAR *InName, TCHAR *OutName, UBOOL Create, UBOOL Throw)
{
    const TCHAR *Dot;
    while ((Dot = wcschr(InName, '.')) != 0)
    {
        TCHAR PartialName[256];
        INT i;
        for (i = 0; InName + i < Dot && i < 255; i++)
            PartialName[i] = InName[i];
        PartialName[i] = 0;
        if (Create)
            InPackage = CreatePackage(InPackage, NAME_None, NAME_None, PartialName);
        else
        {
            InPackage = StaticFindObject(&PackageClass_ResolveName, InPackage, NAME_None, NAME_None, FName(PartialName, FNAME_Find), 0);
            if (!InPackage)
                return 0;
        }
        InName = Dot + 1;
    }
    wcscpy(OutName, InName);
    return 1;
}

// RVA 0x17630 (defined here for its LTCG convention: OrigInName in EDX).
__declspec(noinline) UObject *UObject::StaticFindObject(UClass *ObjectClass, UObject *InObjectPackage, const TCHAR *OrigInName, UBOOL ExactClass)
{
    UObject *ObjectPackage = InObjectPackage != ANY_PACKAGE ? InObjectPackage : 0;
    TCHAR InName[256];
    if (!ResolveName(ObjectPackage, OrigInName, InName, 0, 0))
        return 0;

    FName ObjectName(InName, FNAME_Find);
    if (ObjectName != NAME_None)
    {
        INT iHash = ObjectName.GetIndex() & 4095;
        for (UObject *Hash = GObjHash[iHash]; Hash; Hash = Hash->HashNext)
        {
            if (Hash->Name == ObjectName
                && ((ObjectPackage == 0 && InObjectPackage == ANY_PACKAGE)
                    || Hash->Outer == ObjectPackage
                    || (InObjectPackage == ANY_PACKAGE && ObjectPackage && Hash->IsIn(ObjectPackage)))
                && (ObjectClass == 0
                    || (ExactClass ? Hash->Class == ObjectClass : Hash->IsA(ObjectClass))))
                return Hash;
        }
    }
    return 0;
}

template<class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

void __stdcall UnnamedListAdd_1d1a0(USound *Sound);

// RVA 0xe4b20
#pragma optimize("", off)
void USound::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (!(Flags & 0x1000))
        Ar << FileType;
    if (Ar.IsLoading() || Ar.IsSaving())
    {
        Ar << FileName;
        Ar << Flags;
        if (Flags & 0x400)
            Ar << Volume;
        if (Ar.Ver() >= 0xad)
            Ar << Radius;
        else
            Radius = 0;

        if ((Flags & 0x100) || (Flags & 0x80) || (Flags & 0x800))
        {
            INT Count;
            if (Ar.IsSaving())
                Count = Sounds.Num();
            Ar << Count;
            if (Ar.IsLoading())
            {
                Sounds.Add(Count);
                Choices.Add(Count);
            }
            for (INT i = 0; i < Count; i++)
            {
                if (Ar.IsSaving())
                {
                    if (Ar.Ver() >= 0xa7)
                    {
                        FName Name = Sounds(i)->GetFName();
                        Ar << Name;
                    }
                    else
                    {
                        FString Name(Sounds(i)->GetName());
                        Ar << Name;
                    }
                }
                if (Ar.IsLoading())
                {
                    USound *S = 0;
                    if (Ar.Ver() >= 0xa7)
                    {
                        FName Name;
                        Ar << Name;
                        S = Cast<USound>(StaticFindObject(USound::StaticClass(), ANY_PACKAGE, NAME_None, NAME_None, Name, 0));
                        if (!S)
                            S = Cast<USound>(StaticLoadObject(USound::StaticClass(), GetOuter(), NAME_None, NAME_None, Name, 0, LOAD_Quiet | LOAD_NoWarn, 0));
                    }
                    else
                    {
                        FString Name;
                        Ar << Name;
                        S = Cast<USound>(StaticFindObject(USound::StaticClass(), ANY_PACKAGE, *Name, 0));
                        if (!S)
                            S = Cast<USound>(StaticLoadObject(USound::StaticClass(), GetOuter(), *Name, 0, LOAD_Quiet | LOAD_NoWarn, 0));
                    }
                    UnnamedListAdd_1d1a0(S);
                    Sounds(i) = S;
                }
                Ar << Choices(i);
            }
        }
        else if (Flags & 0x2000)
        {
            if (Ar.IsLoading())
                Choices.Add(1);
            Ar << Choices(0);
        }
        else if (!(Flags & 0x4))
        {
            Ar << RawData;
        }
    }
    else
    {
        Ar.CountBytes(OriginalSize, OriginalSize);
    }
}
#pragma optimize("", on)

// Scaffolding for the link, not part of the unit.
void Escape(void *);
extern UClass DriverClassA, DriverClassB;
// Retail also calls this one from objects built without link-time code generation.
const TCHAR *(FString::*GStringText)() const = &FString::operator*;
void Driver_e4b20(USound *S, FArchive *Ar, UObject *O, const TCHAR *N, const TCHAR *M, UBOOL E, FString *Strs)
{
    Escape(&GMalloc);
    Escape(&FName::Names);
    Escape(&FName::NameHash);
    Escape(&FName::Available);
    Escape(&UObject::GObjHash);
    Escape(&USound::PrivateStaticClass);
    Escape(&GLazyLoadFlags);
    Escape(&GLazyLoadEnabled);
    UBOOL (*ResolveByString)(UObject *&, const TCHAR *, TCHAR *, UBOOL, UBOOL) = &UObject::ResolveName;
    Escape((void *)ResolveByString);
    USound *(*CastSound)(UObject *) = &Cast<USound>;
    Escape((void *)CastSound);
    UBOOL (UObject::*IsAFn)(UClass *) const = &UObject::IsA;
    Escape(&IsAFn);
    UObject::StaticFindObject(&DriverClassA, ANY_PACKAGE, N, 0);
    UObject::StaticFindObject(&DriverClassB, O, M, E);
    UObject::StaticFindObject(&DriverClassA, O, N, 1);
    UObject::StaticFindObject(0, O, M, 0);
    for (INT i = 0; i < 4; i++)
    {
        *Ar << S[i].RawData;
        *Ar << Strs[i];
    }
    S->USound::Serialize(*Ar);
}
