// cruise_missile_head_methods.cpp -- AECruiseMissileHead: the open head of the missile with its
// wires
#include "../../actor/controllers.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../materials/material.h"
#include "../../object/class.h"
#include "../player/echelon_player_controller.h"
#include "cruise_missile.h"
#include "cruise_missile_head.h"

// AECruiseMissileHead::CollectTextures: overrides the virtual function in slot 142. Adds the mark
// of a chosen wire.
UBOOL AECruiseMissileHead::CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectTextures(tex, _zonebits)) {
        if (selMaterial)
            selMaterial->CollectStreamedTextures(tex);
        return 1;
    }
    return 0;
}

// AECruiseMissileHead::CustomizeViewPosRot: overrides the virtual function in slot 178. Where the
// camera looks at the head on a split screen.
void AECruiseMissileHead::CustomizeViewPosRot(FVector &relPos, FRotator &relRot)
{
    if (XLevel->Engine->bMultiplayer && !XLevel->Engine->bOnline) {
        relPos = FVector(185.5f, 5.0f, -22.0f);
        relRot = FRotator(-3000, 29000, 0);
    }
}

// AECruiseMissileHead::CreateWire: puts one wire in its place and makes it when it is missing.
void AECruiseMissileHead::CreateWire(AEGameplayObject **wire, INT i)
{
    if (bInverted)
        i += 4;
    if (!*wire)
        *wire = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
    (*wire)->SetCollision(0);
    (*wire)->SetStaticMesh(WireMeshes(i));
    (*wire)->SetBase(this);
    (*wire)->SetRelativeLocation(GDefaultVector);
    (*wire)->SetRelativeRotation(FRotator(0, 0, 0));
    (*wire)->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
    (*wire)->bRemote = Defuser->bRemote;
    (*wire)->bElectricObject = bElectricObject;
}

// AECruiseMissileHead::RefreshWires: marks the chosen wire. The wire that disarms the missile is
// warm.
void AECruiseMissileHead::RefreshWires()
{
    for (INT i = 0; i < 4; i++) {
        AEGameplayObject *Wire = Wires(i);
        Wire->bSideFadeEffect = 0;
        Wire->HeatIntensity = i != Missile->GetChosenWire(this) ? 0.0f : 1.0f;
        if (i != iSelectedWire)
            Wire->Skins.Empty(1);
        else
            Wire->Skins.AddItem(selMaterial);
    }
}

// AECruiseMissileHead::InitAll: makes the wires and chooses the first one.
void AECruiseMissileHead::InitAll()
{
    if (!Wires.Num())
        Wires.AddZeroed(4);
    for (INT i = 0; i < 4; i++)
        CreateWire(&Wires(i), i);
    iSelectedWire = 0;
    RefreshWires();
}

// AECruiseMissileHead::SelectWire: chooses the next wire or the one before it.
void AECruiseMissileHead::SelectWire(const UBOOL &bNext)
{
    iSelectedWire += bNext ? 1 : -1;
    if (iSelectedWire < 0)
        iSelectedWire = 3;
    else if (iSelectedWire >= 4)
        iSelectedWire = 0;
    if (Defuser)
        Defuser->eventAltComCancel(1);
    RefreshWires();
}
