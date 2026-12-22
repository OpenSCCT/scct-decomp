// versus_sbase_weapon_laser_link.cpp -- link context of ASWeaponAttaque::UpdateLaser: the moves of
// the level and the attachment of a projector. Not recorded.
#include "versus_sbase_devices_layout.h"

UBOOL MoveActorTo(ULevel *Level, AActor *Actor, FLOAT Distance, INT Angles, FCheckResult *Hit,
                  UBOOL bTest);

// FAKEMATCH: the original is ULevel::MoveActor, 0x11b780. This body only reads what it is given,
// fills in Hit and keeps no address.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bUnused)
{
    FCheckResult Result = Hit;
    UBOOL bMoved = MoveActorTo(this, Actor, Delta.X + Delta.Y + Delta.Z,
                               NewRotation.Pitch + NewRotation.Yaw + NewRotation.Roll, &Result,
                               bTest | bIgnorePawns | bIgnoreBases | bNoFail | bUnused);
    Hit = Result;
    return bMoved;
}

// FAKEMATCH: the original is ULevel::FarMoveActor, 0x11b4b0. This body only reads what it is given
// and keeps no address.
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bUnk5)
{
    FCheckResult Result;
    return MoveActorTo(this, Actor, Destination.X + Destination.Y + Destination.Z, 0, &Result,
                       bTest | bNoCheck | bUnk5);
}

// FAKEMATCH: the original is ULevel::SingleLineCheck, 0x11d200. This body only reads what it is
// given, fills in Hit and keeps no address.
__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    FCheckResult Result = Hit;
    UBOOL bClear = MoveActorTo(this, SourceActor, End.X + End.Y + End.Z + Start.X + Start.Y
                               + Start.Z + Extent.X + Extent.Y + Extent.Z, TraceFlags, &Result, 0);
    Hit = Result;
    return bClear;
}

extern FVector *GMathZero;               // the pointer at 0x10ccacc0, name invented
extern FLOAT GLastTraceTime;
extern INT GLastTraceItem;

// FAKEMATCH: the original is FCheckResult's constructor, 0x927b0, without the statements in the
// body. They make it too large for the link to expand where the call is conditional, as in retail,
// and show that no floating-point value stays in a register across the call.
FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(*GMathZero), Normal(*GMathZero), Primitive(0), Time(InTime),
      Item(-1), Material(0), bNonBlocking(0)
{
    GLastTraceTime = InTime * 2.0f;
    GLastTraceItem = Item + 1;
}

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
};
extern FMalloc *GMalloc;

struct UViewportFrame {                 // the parts of the client the attachment looks at
    BYTE  unk_0[0x58];
    UBOOL unk_58;
};
struct UClientViewport {
    BYTE            unk_0[0x38];
    UViewportFrame *unk_38;
};
struct UClientView {
    BYTE             unk_0[0x28];
    UClientViewport **Viewports;
    BYTE             unk_2c[0x54 - 0x2c];
    UBOOL            unk_54;
};
extern UClientView *GClient;

struct FProjectorRenderInfo {
    void *VTable;
    INT   RefCount;
    BYTE  unk_8[0x160 - 8];
};
FProjectorRenderInfo *__stdcall InitRenderInfo(FProjectorRenderInfo *Info, AProjector *Projector,
                                               FLOAT LifeTime);

// AProjector::AttachToActor, 0xc66b0. Name invented.
__declspec(noinline) void AProjector::AttachToActor(AActor *Actor)
{
    if (!Actor)
        return;
    if (GClient && (!GClient->unk_54 || !GClient->Viewports[0]))
        return;
    if (!ProjTexture || Level->NetMode == 1)
        return;
    VirtualSlot81();
    FProjectorRenderInfo *Info =
        (FProjectorRenderInfo *)GMalloc->Malloc(sizeof(FProjectorRenderInfo),
                                                L"FProjectorRenderInfo");
    RenderInfo = Info ? InitRenderInfo(Info, this, 0) : 0;
    if (RenderInfo) {
        RenderInfo->RefCount++;
        Actor->AttachProjector(this);
    }
}

// Scaffolding for the link: the escaped member pointers hold the bodies to the member convention.
void Escape(void *);
void Driver_WeaponLaserLink(AProjector **Projectors, AActor **Actors)
{
    UBOOL (ULevel::*Move)(AActor *, const FVector &, const FRotator &, FCheckResult &, UBOOL, UBOOL,
                          UBOOL, UBOOL, UBOOL) = &ULevel::MoveActor;
    UBOOL (ULevel::*FarMove)(AActor *, const FVector &, UBOOL, UBOOL, UBOOL) =
        &ULevel::FarMoveActor;
    Escape(&GMathZero);
    Escape(&Move);
    Escape(&FarMove);
    Projectors[0]->AttachToActor(Actors[0]);
    Projectors[1]->AttachToActor(Actors[1]);
}
