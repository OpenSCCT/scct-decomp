// Work item 0305 (w3): Versus RVA 0x1060f0-0x10647c, Engine.
// This stretch was built with /GL and linked with /LTCG: the rain-object
// constructor (0x106140) takes `this` in EDI and its owner on the stack, the
// TArray<FRainDrop> serializer (0x1061b0) takes the archive in EAX and the
// array in EBX, the element serializer (0x106260) takes the element in EAX and
// the archive in ESI, and ULevel::DestroyActor (0x11a790) takes `this` on the
// stack (written here as a __stdcall member).
// Class names other than AERainVolume (reflected vtable 0x303c40) are neutral.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/exec.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "../core/core_globals.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../object/cache_ids.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_count.h"
#include "../core/array_clear.h"
#include "../object/subsystem.h"
#include "../object/system_object.h"
#include "../object/object_unmerged.h"
#include "../actor/info.h"
#include "../actor/controller.h"
#include "../actor/volume.h"
#include "../actor/game_info.h"
#include "../actor/hud.h"
#include "../actor/pawn.h"

#pragma pack(push, 4)

class UClass;
class FOutputDevice;
class ULevel;

inline void *operator new(unsigned int, void *Mem) { return Mem; }

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

template<class T> inline FArchive &operator<<(FArchive &Ar, TArray<T> &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(&((T *)A.Data)[A.FArray::Add(1, sizeof(T))]) T;
    } else {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

inline FArchive &operator<<(FArchive &Ar, FColor &C)
{
    return Ar << C.R << C.G << C.B << C.A;
}

// 24-byte element of the rain object's array (neutral name).
struct FRainDrop
{
    FVector Location;
    FColor Color;
    FLOAT Param0;
    FLOAT Param1;
};

class UEngine : public USubsystem, public FExec
{
};

class ULevel : public UObject
{
public:
    BYTE unk_28[0xf0 - 0x28];
    UEngine *Engine;                    // +0xf0
    UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);                    // 0xf6450
    // FAKEMATCH: the original is an ordinary member function; the link passes its
    // object on the stack, which __stdcall imitates here.
    UBOOL __stdcall DestroyActor(AActor *Actor, UBOOL bNetForce);        // 0x11a790
};

// Render-resource style members built by the rain object (0xa2f40, 0x1126e0):
// a TArray, a cache id from the global counter and a revision.

class FRainStreamA
{
public:
    virtual void V00();
    TArray<FRainDrop> Items;
    QWORD CacheId;
    INT Revision;
    FRainStreamA();
};
class FRainStreamB
{
public:
    virtual void V00();
    TArray<FRainDrop> Items;
    QWORD CacheId;
    INT Revision;
    FRainStreamB();
};
// RVA 0xa2f40 and 0x1126e0 (defined so the link gives them their ESI
// convention; retail does not inline them).
__declspec(noinline) FRainStreamA::FRainStreamA() { CacheId = MakeCacheID(CID_RenderVertices); Revision = 0; }
__declspec(noinline) FRainStreamB::FRainStreamB() { CacheId = MakeCacheID(CID_RenderIndices); Revision = 0; }

extern FVector *GRainVecA;
extern FVector *GRainVecB;

// Base of the rain object (vtable 0x10c0bae8, neutral name).
class URainBase : public UObject
{
public:
    FVector VecA;                       // +0x28
    FVector VecB;                       // +0x34
    INT Field40;
    TArray<INT> Items44;
    URainBase() : VecA(*GRainVecA), VecB(*GRainVecB), Field40(0) {}
};

// Rain object (vtable 0x10c0b368, neutral name).
class URainObject : public URainBase
{
public:
    AERainVolume *Volume;               // +0x50
    FRainStreamA StreamA;               // +0x54
    FRainStreamB StreamB;               // +0x70
    URainObject(AERainVolume *InVolume);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    void *operator new(unsigned int, UObject *InOuter, FName InName = FName(NAME_None), DWORD SetFlags = 0)
    {
        return StaticAllocateObject(StaticClass(), InOuter, InName, SetFlags);
    }
};

// RVA 0x1060f0.
void AERainVolume::CreateRain()
{
    if (m_pPrimitive == 0)
        m_pPrimitive = (UERainPrimitive *)new(this, NAME_None) URainObject(this);
}

// RVA 0x106140.
URainObject::URainObject(AERainVolume *InVolume)
    : Volume(InVolume)
{
}

// RVA 0x1ea40 (published elsewhere; defined here so the link gives it its
// register convention).
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        Ar.Serialize(&I.Value, 4);
    } else {
        INT Original = I.Value;
        DWORD V = Original >= 0 ? Original : -Original;
        BYTE B0 = ((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40));
        I.Value = 0;
        Ar << B0;
        if (B0 & 0x40) {
            V >>= 6;
            BYTE B1 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
            Ar << B1;
            if (B1 & 0x80) {
                V >>= 7;
                BYTE B2 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                Ar << B2;
                if (B2 & 0x80) {
                    V >>= 7;
                    BYTE B3 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                    Ar << B3;
                    if (B3 & 0x80) {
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
    }
    return Ar;
}

// RVA 0x106260: FArchive& operator<<(FArchive&, FRainDrop&).
FArchive &operator<<(FArchive &Ar, FRainDrop &D)
{
    return Ar << D.Location << D.Color << D.Param0 << D.Param1;
}

// RVA 0x1061b0 is TArray<FRainDrop>'s operator<< (template above).
FArchive &SerializeRainDrops(FArchive &Ar, TArray<FRainDrop> &A)
{
    return Ar << A;
}

// Object that owns a spawned actor at +0x30 (neutral name).
class UActorHolder : public UObject
{
public:
    INT Field28;
    INT Field2c;
    AActor *SpawnedActor;               // +0x30
    void Destroy();
};

// RVA 0x1062e0.
void UActorHolder::Destroy()
{
    if (GIsRunning && SpawnedActor) {
        ULevel *Level = SpawnedActor->GetLevel();
        ((APlayerController *)SpawnedActor)->Player = 0;
        Level->DestroyActor(SpawnedActor, 1);
        SpawnedActor = 0;
    }
    UObject::Destroy();
}

// Player-side exec handler; `this` is the FExec subobject at +0x28.
class UPlayerBase : public UObject
{
};
class UExecPlayer : public UPlayerBase, public FExec
{
public:
    APlayerController *Actor;           // +0x2c (FExec+4)
    BYTE unk_30[0x50 - 0x30];
    UActorHolder *Holder;               // +0x50 (FExec+0x28)
    UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

// RVA 0x106320.
UBOOL UExecPlayer::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (!Actor)
        return 0;
    if (Actor->GetLevel()->Exec(Cmd, Ar))
        return 1;
    if (Actor->Level && Actor->Level->Game && Actor->Level->Game->ScriptConsoleExec(Cmd, Ar, Actor->Pawn))
        return 1;
    if (Actor->myHUD && Actor->myHUD->ScriptConsoleExec(Cmd, Ar, Actor->Pawn))
        return 1;
    if (Actor->CheatManager && ((UObject *)Actor->CheatManager)->ScriptConsoleExec(Cmd, Ar, Actor->Pawn))
        return 1;
    if (Actor->ScriptConsoleExec(Cmd, Ar, Actor->Pawn))
        return 1;
    if (Actor->PlayerInput && ((UObject *)Actor->PlayerInput)->ScriptConsoleExec(Cmd, Ar, Actor->Pawn))
        return 1;
    if (Actor->Pawn && Actor->Pawn->ScriptConsoleExec(Cmd, Ar, Actor->Pawn))
        return 1;
    if (Actor->XLevel->Engine->Exec(Cmd, Ar))
        return 1;
    if (GSys && GSys->Exec(Cmd, Ar))
        return 1;
    if (Holder->SpawnedActor && Holder->SpawnedActor->ScriptConsoleExec(Cmd, Ar, Actor->Pawn))
        return 1;
    return 0;
}

#pragma pack(pop)

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_1060f0(AERainVolume *V)
{
    Escape(&GError); Escape(&GRainVecA); Escape(&GRainVecB); Escape(&GCacheIdCounter);
    void (AERainVolume::*F)() = &AERainVolume::CreateRain;
    Escape(&F);
    (V->*F)();
}
void Driver_1061b0(FArchive *Ar, TArray<FRainDrop> *A)
{
    SerializeRainDrops(*Ar, *A);
}
void Driver_1062e0(void *Mem)
{
    Escape(&GIsRunning);
    Escape(new(Mem) UActorHolder);
}
void Driver_106320(void *Mem)
{
    Escape(&GSys);
    Escape(new(Mem) UExecPlayer);
}
