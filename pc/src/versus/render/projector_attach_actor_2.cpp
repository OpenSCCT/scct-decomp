// Work item w3 0156: Versus RVA 0xc6790-0xc6a1a.
// AProjector natives (UnProjector.cpp): execAbandonProjector, execAttachActor,
// execDetachActor, and AProjector::ShouldTrace (vtable slot 43).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_add_item.h"
#include "../core/array_remove.h"
#include "../core/array_find.h"
#include "../actor/info.h"
#include "../actor/projectors.h"
#include "../script/frame.h"

#define NULL 0
#define INDEX_NONE -1

enum ETraceFlags { TRACE_Projectors = 0x4000 };

#define P_GET_FLOAT(var) FLOAT var = 0.f; Stack.Step(Stack.Object, &var);
#define P_GET_ACTOR(var) AActor *var = NULL; Stack.Step(Stack.Object, &var);
#define P_FINISH Stack.Code++;

class FProjectorRenderInfo
{
public:
    INT unk_0;
    INT ReferenceCount;
    DOUBLE LastRenderTime;  // 0x08
    DOUBLE Expires;         // 0x10
    FProjectorRenderInfo *AddReference() { ReferenceCount++; return this; }
    UBOOL Render(DOUBLE CurrentTime);  // 0x9e510 (LTCG: this in EDX), another object
    void RemoveReference()
    {
        if (--ReferenceCount == 0)
            GMalloc->Free(this);
    }
};

class ULevel;

class ULevel
{
public:
    BYTE unk_0[0x4ac8];
    TArray<TArray<FProjectorRenderInfo *> *> ProjectorLists;  // 0x4ac8 (name is a guess)
};

// RVA 0xc6790
void AProjector::execAbandonProjector(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Lifetime);
    P_FINISH;
    if (RenderInfo && Lifetime != 0.f)
        RenderInfo->Expires = Lifetime + Level->TimeSeconds;
    Abandon();
}

// RVA 0xc6800
void AProjector::execAttachActor(FFrame &Stack, RESULT_DECL)
{
    P_GET_ACTOR(Actor);
    P_FINISH;
    if (RenderInfo && Actor)
    {
        for (INT i = 0; i < Actor->Projectors.Num(); i++)
        {
            if (!Actor->Projectors(i)->Render(Level->TimeSeconds))
            {
                Actor->Projectors.Remove(i);
                i--;
            }
        }
        if (Actor->Projectors.FindItemIndex(RenderInfo) == INDEX_NONE)
            Actor->Projectors.AddItem(RenderInfo->AddReference());
        XLevel->ProjectorLists.AddUniqueItem(&Actor->Projectors);
    }
}

// RVA 0xc6930
void AProjector::execDetachActor(FFrame &Stack, RESULT_DECL)
{
    P_GET_ACTOR(Actor);
    P_FINISH;
    if (RenderInfo && Actor)
    {
        INT Index = Actor->Projectors.FindItemIndex(RenderInfo);
        if (Index != INDEX_NONE)
        {
            RenderInfo->RemoveReference();
            Actor->Projectors.Remove(Index);
        }
        if (Projectors.Num() == 0)
            XLevel->ProjectorLists.RemoveItem(&Actor->Projectors);
    }
}

// RVA 0xc6a00
UBOOL AProjector::ShouldTrace(AActor *SourceActor, DWORD TraceFlags)
{
    if (TraceFlags & TRACE_Projectors)
        return 1;
    return AActor::ShouldTrace(SourceActor, TraceFlags);
}

// Out-of-line callees from other objects. Retail compiled them in the same
// LTCG link, so they are defined here only so the linker gives their call
// sites retail's register conventions; they are stand-ins, not matched units.
template <class T> __declspec(noinline) INT TArray<T>::AddUniqueItem(const T &Item)
{
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return Index;
    return AddItem(Item);
}

template <class T> __declspec(noinline) INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            Remove(Index--);
    return OriginalNum - ArrayNum;
}

// Global at retail 0x10c9245c read by Render (layout from work item 0360).
struct FUnnamed_9e510_Inner { BYTE unk_0[0x58]; INT Flag; };
struct FUnnamed_9e510_Mid { BYTE unk_0[0x38]; FUnnamed_9e510_Inner *Inner; };
struct FUnnamed_9e510_Global
{
    BYTE unk_0[0x28];
    FUnnamed_9e510_Mid *Mid;    // 0x28
    BYTE unk_2c[0x4c - 0x2c];
    INT A;                      // 0x4c
    BYTE unk_50[4];
    INT B;                      // 0x54
};
extern FUnnamed_9e510_Global *GUnnamed_c9245c;

// RVA 0x9e510 (decoded in work item 0360).
__declspec(noinline) UBOOL FProjectorRenderInfo::Render(DOUBLE CurrentTime)
{
    if (Expires != 0.0 && !(GUnnamed_c9245c->A && GUnnamed_c9245c->B && GUnnamed_c9245c->Mid->Inner->Flag))
        goto Expired;
    if (Expires != 0.0)
    {
        if (Expires <= CurrentTime)
            goto Expired;
        if (LastRenderTime != 0.0 && CurrentTime - LastRenderTime > 1.0)
            goto Expired;
    }
    LastRenderTime = CurrentTime;
    return 1;
Expired:
    RemoveReference();
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_c6800()
{
    Escape(&GNatives);
    Escape(&GMalloc);
    Escape(&GUnnamed_c9245c);
    Native Table[3] = { (Native)&AProjector::execAbandonProjector, (Native)&AProjector::execAttachActor,
                        (Native)&AProjector::execDetachActor };
    Escape(Table);
}
UBOOL Driver_9e510(FProjectorRenderInfo *R, DOUBLE T) { return R->Render(T) + R[1].Render(T + 1.0); }
