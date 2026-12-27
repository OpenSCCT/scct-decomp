// url.cpp -- FURL: parsing, comparing and writing addresses

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../core/config_cache.h"
#include "../core/containers.h"
#include "url.h"
#include "../core/string_compare.h"
#include "url_layout.h"
#include "../core/array_new.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" void *__cdecl appMemcpy(void *Dest, const void *Src, INT Count);

FArchive &operator<<(FArchive &Ar, FString &S);
FArchive &operator<<(FArchive &Ar, TArray<FString> &A);

// FURL::StaticInit
void FURL::StaticInit()
{
    const TCHAR *S;
    if ((S = GConfig->GetStr(L"URL", 0, L"Protocol", 0)) != 0)
        DefaultProtocol = S;
    if ((S = GConfig->GetStr(L"URL", 0, L"ProtocolDescription", 0)) != 0)
        DefaultProtocolDescription = S;
    if ((S = GConfig->GetStr(L"URL", 0, L"Name", 0)) != 0)
        DefaultName = S;
    if ((S = GConfig->GetStr(L"URL", 0, L"Map", 0)) != 0)
        DefaultMap = S;
    if ((S = GConfig->GetStr(L"URL", 0, L"LocalMap", 0)) != 0)
        DefaultLocalMap = S;
    if ((S = GConfig->GetStr(L"URL", 0, L"Host", 0)) != 0)
        DefaultHost = S;
    if ((S = GConfig->GetStr(L"URL", 0, L"Portal", 0)) != 0)
        DefaultPortal = S;
    if ((S = GConfig->GetStr(L"URL", 0, L"MapExt", 0)) != 0)
        DefaultMapExt = S;
    if ((S = GConfig->GetStr(L"URL", 0, L"SaveExt", 0)) != 0)
        DefaultSaveExt = S;
    GConfig->GetInt(L"URL", 0, L"Port", DefaultPort, 0);
}

// FURL::StaticExit
void FURL::StaticExit()
{
    DefaultProtocol = L"";
    DefaultProtocolDescription = L"";
    DefaultName = L"";
    DefaultMap = L"";
    DefaultLocalMap = L"";
    DefaultHost = L"";
    DefaultPortal = L"";
    DefaultMapExt = L"";
    DefaultSaveExt = L"";
}

// operator<<(FArchive &, FURL &)
FArchive &operator<<(FArchive &Ar, FURL &U)
{
    Ar << U.Protocol << U.Host << U.Map << U.Portal << U.Op << U.Port << U.Valid;
    return Ar;
}

// FURL::FURL(const TCHAR *)
FURL::FURL(const TCHAR *LocalFilename)
    : Protocol(DefaultProtocol)
    , Host(DefaultHost)
    , Port(DefaultPort)
    , Map(LocalFilename ? FString(LocalFilename) : DefaultMap)
    , Op()
    , Portal(DefaultPortal)
    , Valid(1)
{
}

// Scaffolding for the link, not part of the units.

// Exact retail body of FString::operator=(const TCHAR *) (core/string_operators.cpp).
__declspec(noinline) FString &FString::operator=(const TCHAR *Other)
{
    if (Other != (const TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) {
                ArrayNum = 0;
                ArrayMax = 0;
                GMalloc->Free(Data);
                Data = 0;
            }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = (INT)wcslen(Other) + 1;
                Data = (TCHAR *)GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

// operator<<
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.ArIsLoading && !Ar.ArIsSaving) {
        Ar.Serialize(&I.Value, sizeof(I.Value));
        return Ar;
    }
    INT Original = I.Value;
    DWORD V = Original < 0 ? -Original : Original;
    BYTE B0 = (BYTE)(((Original >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40)));
    I.Value = 0;
    Ar.Serialize(&B0, 1);
    if (B0 & 0x40) {
        V >>= 6;
        BYTE B1 = (BYTE)((V < 0x80) ? V : ((V & 0x7f) + 0x80));
        Ar.Serialize(&B1, 1);
        I.Value = B1 & 0x7f;
    }
    if (B0 & 0x80)
        I.Value = -I.Value;
    return Ar;
}

void FString_Empty(FString &S, INT Slack);
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FString &S)
{
    Ar.CountBytes(S.ArrayNum * sizeof(TCHAR), S.ArrayMax * sizeof(TCHAR));
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        FString_Empty(S, NewNum);
        S.ArrayNum = NewNum;
        Ar.Serialize(S.Data, NewNum * sizeof(TCHAR));
    } else {
        Ar << AR_INDEX(S.ArrayNum);
        Ar.Serialize(S.Data, S.ArrayNum * sizeof(TCHAR));
    }
    return Ar;
}

inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);

// FURL::String, FURL::IsInternal, FURL::IsLocalInternal.

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);

// FURL::IsInternal
UBOOL FURL::IsInternal() const
{
    return appStricmp(*Protocol, *DefaultProtocol) == 0;
}

// FURL::IsLocalInternal
UBOOL FURL::IsLocalInternal() const
{
    return IsInternal() && Host.Len() == 0;
}

// FArray::Add and the text assignment stand here with their own bodies: link-time code
// generation expands the first and passes the second its operands in registers.

// FArray::Add, the function of the unit at 0x44e0
INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (Data == 0)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// FURL::AddOption, 0x134440
void FURL::AddOption(const TCHAR *Str)
{
    INT Match = wcschr(Str, '=') ? wcschr(Str, '=') + 1 - Str : appStrlen(Str) + 1;
    INT i;
    for (i = 0; i < Op.Num(); i++) {
        if (_wcsnicmp(*Op(i), Str, Match) == 0)
            break;
    }
    if (i == Op.Num())
        new (Op) FString(Str);
    else
        Op(i) = Str;
}

// Scaffolding for the link, not part of the units.
void Driver_134440(FURL *URL, const TCHAR *Text)
{
    Escape(&GMalloc);
    URL->AddOption(Text);
}

void Driver_1331f0(FString *S, const TCHAR *T)
{
    Escape(&GConfig);
    Escape(&GMalloc);
    Escape((void *)&FURL::StaticInit);
    *S = T;
    FURL::StaticInit();
}

void Driver_133390(FString *S, const TCHAR *T)
{
    Escape(&GMalloc);
    Escape((void *)&FURL::StaticExit);
    *S = T;
    FURL::StaticExit();
}

void Driver_133420(FArchive *Ar, FURL *U, FString *S)
{
    *Ar << *S;
    Escape(&(*Ar << *U));
}

void Driver_133490(void *Mem1, void *Mem2, const TCHAR *Filename)
{
    Escape(&FURL::DefaultProtocol);
    Escape(&FURL::DefaultHost);
    Escape(&FURL::DefaultPort);
    Escape(&FURL::DefaultMap);
    Escape(&FURL::DefaultPortal);
    FURL *A = new(Mem1) FURL(0);
    FURL *B = new(Mem2) FURL(Filename);
    Escape(A);
    Escape(B);
}

void SinkBool(UBOOL);

#pragma inline_depth(0)
void Driver_1343a0(const FURL *U1, const FURL *U2)
{
    Escape(&FURL::DefaultProtocol);
    SinkBool(U1->IsInternal());
    SinkBool(U2->IsInternal());
}

void Driver_1343f0(const FURL *U1)
{
    Escape(&FURL::DefaultProtocol);
    SinkBool(0);
    SinkBool(U1->IsLocalInternal());
    SinkBool(U1->IsLocalInternal());
}
#pragma inline_depth()
