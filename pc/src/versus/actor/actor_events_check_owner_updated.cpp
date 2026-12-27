// Work item 0049 (vwork4): Versus RVA 0x12f660-0x12f98b, 6 functions.
// Four AActor probe-event wrappers (0x12f660, 0x12f6a0, 0x12f6f0, 0x12f760)
// and CheckOwnerUpdated on AActor (0x12f7c0, vtable slot 52) and
// ASPawnAttaque (0x12f870, vtable slot 52), compiled with VC7.0 /GL /LTCG.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../core/mem_stack.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "actor_types.h"
#include "../core/qword.h"
#include "../game/pawn/spawns.h"
#include "controller.h"
#include "../script/frame.h"

typedef unsigned int UINT;

inline void *appMalloc(INT Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

struct FTaggedMemory
{
    FTaggedMemory *Next;
    INT DataSize;
    BYTE Data[1];
};

inline void *operator new(unsigned int Size, FMemStack &Mem, INT Count = 1, INT Align = 8)
{
    return Mem.PushBytes(Size * Count, Align);
}

#pragma pack(push, 4)

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.GetIndex() < NAME_ProbeFirst
        || ProbeName.GetIndex() >= NAME_ProbeEnd
        || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}
#pragma pack(pop)

class UFunction;

class ULevel
{
public:
    BYTE unk_0[0x3a50];
    FActorLink *NewlySpawned;   // +0x3a50
    UBOOL InTick;               // +0x3a54
    UBOOL Ticked;               // +0x3a58
};

// RVA 0x12f660 (LTCG: this in ESI).
__declspec(noinline) void AActor::eventEndedRotation()
{
    if (IsProbing(NAME_EndedRotation))
        ProcessEvent(FindFunctionChecked(NAME_EndedRotation), 0);
}

// RVA 0x12f6a0 (LTCG: this in ESI, arg on stack, ret 4).
__declspec(noinline) void AActor::eventPostTouch(AActor *A)
{
    if (IsProbing(NAME_PostTouch))
    {
        struct { AActor *A; } Parms;
        Parms.A = A;
        ProcessEvent(FindFunctionChecked(NAME_PostTouch), &Parms);
    }
}

// RVA 0x12f6f0 (LTCG: this in ESI, args on stack, ret 0x10).
__declspec(noinline) UBOOL AController::eventNotifyHitWall(FVector V, AActor *A)
{
    struct AController_eventNotifyHitWall_Parms { FVector V; AActor *A; UBOOL ReturnValue; } Parms;
    Parms.ReturnValue = 0;
    if (IsProbing(NAME_NotifyHitWall))
    {
        Parms.V = V;
        Parms.A = A;
        ProcessEvent(FindFunctionChecked(NAME_NotifyHitWall), &Parms);
    }
    return Parms.ReturnValue;
}

// RVA 0x12f760 (LTCG: this in ESI, args on stack, ret 0x10).
__declspec(noinline) void AActor::eventHitWall(FVector V, AActor *A)
{
    if (IsProbing(NAME_HitWall))
    {
        struct AActor_eventHitWall_Parms { FVector V; AActor *A; } Parms;
        Parms.V = V;
        Parms.A = A;
        ProcessEvent(FindFunctionChecked(NAME_HitWall), &Parms);
    }
}

// RVA 0x12f7c0 (AActor vtable slot 52, LTCG).
UBOOL AActor::CheckOwnerUpdated()
{
    if (Owner && (UBOOL)Owner->bTicked != XLevel->Ticked)
    {
        XLevel->NewlySpawned = new (GMem) FActorLink(this, XLevel->NewlySpawned);
        return 0;
    }
    return 1;
}

// RVA 0x12f870 (ASPawnAttaque vtable slot 52, LTCG).
// Near miss: retail inlines the first new(GMem) (Owner branch) and calls
// operator new(8, GMem, 1, 8) (0x9e4d0) out-of-line for the second (Controller
// branch); in a standalone LTCG link VC7.0 inlines both calls.
UBOOL APawn::CheckOwnerUpdated()
{
    if (Owner && (UBOOL)Owner->bTicked != XLevel->Ticked)
    {
        XLevel->NewlySpawned = new (GMem) FActorLink(this, XLevel->NewlySpawned);
        return 0;
    }
    if (Controller && (UBOOL)Controller->bTicked != XLevel->Ticked)
    {
        XLevel->NewlySpawned = new (GMem) FActorLink(this, XLevel->NewlySpawned);
        return 0;
    }
    return 1;
}

// RVA 0x577c0 (FMemStack::AllocateNewChunk), copied from versus_vd3_item_0234.cpp
// so LTCG gives it its retail convention (MinSize in EAX, this in EDI).
BYTE *FMemStack::AllocateNewChunk(INT MinSize)
{
    FTaggedMemory *Chunk = 0;
    for (FTaggedMemory **Link = &UnusedChunks; *Link; Link = &(*Link)->Next)
    {
        if ((*Link)->DataSize >= MinSize)
        {
            Chunk = *Link;
            *Link = (*Link)->Next;
            break;
        }
    }
    if (!Chunk)
    {
        INT DataSize = Max(MinSize, DefaultChunkSize - (INT)sizeof(FTaggedMemory));
        Chunk = (FTaggedMemory *)appMalloc(DataSize + sizeof(FTaggedMemory), L"MemChunk");
        Chunk->DataSize = DataSize;
    }
    Chunk->Next = TopChunk;
    TopChunk = Chunk;
    Top = Chunk->Data;
    End = Top + Chunk->DataSize;
    return Top;
}

// Scaffolding for the LTCG link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);

void Driver_12f660(AActor *A, AActor *B, AActor *C)
{
    A->eventEndedRotation();
    B->eventEndedRotation();
    C->eventEndedRotation();
}

void Driver_12f6a0(AActor *A, AActor *B, AActor *C, AActor *X)
{
    A->eventPostTouch(X);
    B->eventPostTouch(X + 1);
    C->eventPostTouch(0);
}

UBOOL Driver_12f6f0(AController *A, AController *B, AController *C, FVector V, AActor *X)
{
    return A->eventNotifyHitWall(V, X) + B->eventNotifyHitWall(V, X + 1) + C->eventNotifyHitWall(V, 0);
}

void Driver_12f760(AActor *A, AActor *B, AActor *C, FVector V, AActor *X)
{
    A->eventHitWall(V, X);
    B->eventHitWall(V, X + 1);
    C->eventHitWall(V, 0);
}

#pragma inline_depth(0)
void Keep_CheckOwnerUpdated(AActor *Object)
{
    Object->AActor::CheckOwnerUpdated();
}
#pragma inline_depth()

UBOOL Driver_12f7c0(AActor *A, void *Buf)
{
    Escape(&GMem);
    Escape(&GMalloc);
    Escape(&FMemStack::UnusedChunks);
    Escape((void *)&Keep_CheckOwnerUpdated);
    Escape((AActor *)Buf);
    return A->CheckOwnerUpdated();
}

UBOOL Driver_12f870(AActor *A, void *Buf1, void *Buf2)
{
    Escape(&GMem);
    Escape(&GMalloc);
    Escape(&FMemStack::UnusedChunks);
    Escape((void *)&Keep_CheckOwnerUpdated);
    Escape((AActor *)Buf1);
    Escape(new (Buf2) ASPawnAttaque());
    return A->CheckOwnerUpdated();
}
