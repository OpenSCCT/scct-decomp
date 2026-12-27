// level_connection.cpp -- ULevel: listening for players and answering them
//
// Scaffolding for the link, not part of the units.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/guid.h"
#include "../core/archive.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../core/containers.h"

class UObject;

inline INT Abs(INT A) { return A >= 0 ? A : -A; }

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.ArIsLoading && !Ar.ArIsSaving)
    {
        Ar.Serialize(&I.Value, sizeof(I.Value));
        return Ar;
    }
    DWORD V = Abs(I.Value);
    BYTE B0 = ((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40));
    I.Value = 0;
    Ar << B0;
    if (B0 & 0x40)
    {
        V >>= 6;
        BYTE B1 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
        Ar << B1;
        if (B1 & 0x80)
        {
            V >>= 7;
            BYTE B2 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
            Ar << B2;
            if (B2 & 0x80)
            {
                V >>= 7;
                BYTE B3 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                Ar << B3;
                if (B3 & 0x80)
                {
                    V >>= 7;
                    BYTE B4 = V;
                    Ar << B4;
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

// Body approximated, not a match: it stands in so the link gives the call its retail convention.
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FString &A)
{
    Ar.CountBytes(A.ArrayNum * sizeof(TCHAR), A.ArrayMax * sizeof(TCHAR));
    INT SaveNum = A.ArrayNum;
    Ar << AR_INDEX(SaveNum);
    Ar.Serialize(A.Data, SaveNum * sizeof(TCHAR));
    return Ar;
}

// TMap<FString,FString>::TPair (0x1c bytes, as in pc/src/versus/core/config_maps.cpp).
struct TPair
{
    INT HashNext;
    FString Key;
    FString Value;
    TPair();
    ~TPair();
    friend FArchive &operator<<(FArchive &Ar, TPair &F) { return Ar << F.Key << F.Value; }
};
__declspec(noinline) TPair::TPair() {}

// TArray<TPair> (named TPairArray in pc/src/versus/core/config_maps.cpp).
class TPairArray : public FArray
{
public:
    TPair &operator()(INT i) { return ((TPair *)Data)[i]; }
    void CountBytes(FArchive &Ar) { Ar.CountBytes(ArrayNum * sizeof(TPair), ArrayMax * sizeof(TPair)); }
    void Empty(INT Slack);
};
// TPairArray::Empty
__declspec(noinline) void TPairArray::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~TPair();
    FArray::Empty(sizeof(TPair), Slack);
}
inline void *operator new(unsigned int Size, TPairArray &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(TPair));
    return &Array(Index);
}

// operator<<: TArray<TPair> serializer (TMap<FString,FString> pairs).
FArchive &operator<<(FArchive &Ar, TPairArray &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading())
    {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(A) TPair;
    }
    else
    {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

// A script event thunk (UE2 eventXxx pattern).
class UFunction;
class AGameInfo
{
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);  // +0x10
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
    void eventPreLogin(const FString &A, const FString &B, FString &C);
};
struct FPreLoginParms
{
    FString A;
    FString B;
    FString C;
    ~FPreLoginParms();
};
// FPreLoginParms::~FPreLoginParms
__declspec(noinline) FPreLoginParms::~FPreLoginParms() {}

void AGameInfo::eventPreLogin(const FString &A, const FString &B, FString &C)
{
    FPreLoginParms Parms;
    Parms.A = A;
    Parms.B = B;
    Parms.C = C;
    ProcessEvent(FindFunctionChecked(NAME_PreLogin), &Parms);
    C = Parms.C;
}

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appFloor(FLOAT F) { return (INT)floor(F); }
inline INT Clamp(INT X, INT Min, INT Max) { return X < Min ? Min : X < Max ? X : Max; }

// GuidsEqual: FGuid equality.
__declspec(noinline) UBOOL GuidsEqual(const FGuid& X, const FGuid& Y) { return X == Y; }

// Actor predicate.
class AActor
{
public:
    BYTE unk_0[0x214];
    void *Ptr214;            // +0x214
    BYTE unk_218[0x2d9 - 0x218];
    BYTE Byte2d9;            // +0x2d9
    BYTE unk_2da[0x2e8 - 0x2da];
    DWORD Flags2e8;          // +0x2e8
};
__declspec(noinline) UBOOL IsBatchedStaticMesh(AActor *A)
{
    return A->Byte2d9 == 8 && (A->Flags2e8 & 0x800) && A->Ptr214 == 0;
}

// FColor from FPlane.
__declspec(noinline) FColor::FColor(const FPlane& P)
:   B((BYTE)Clamp(appFloor(P.Z * 256.f), 0, 255))
,   G((BYTE)Clamp(appFloor(P.Y * 256.f), 0, 255))
,   R((BYTE)Clamp(appFloor(P.X * 256.f), 0, 255))
,   A((BYTE)Clamp(appFloor(P.W * 256.f), 0, 255))
{
}

void Escape(void *);
UBOOL Driver_f8810(FGuid *X, FGuid *Y) { return GuidsEqual(*X, *Y) + GuidsEqual(*Y, *X); }
UBOOL Driver_f8840(AActor *A, AActor *B) { return IsBatchedStaticMesh(A) + IsBatchedStaticMesh(B); }
inline void *operator new(unsigned int, void *M) { return M; }
void Driver_f8870(FColor *C, FPlane *P, FColor *C2, FPlane *P2) { new (C) FColor(*P); new (C2) FColor(*P2); }
typedef FArchive &(*EntrySerializeFn)(FArchive &, TPairArray &);
void Driver_f8640(FArchive *Ar, TPairArray *A)
{
    EntrySerializeFn Fn = &operator<<;
    Escape(&GMalloc);
    Escape(&Fn);
    *Ar << *A;
}
void Driver_f8750(AGameInfo *O, const FString *A, const FString *B, FString *C) { O->eventPreLogin(*A, *B, *C); }
