// wall_hit_setup.cpp -- AEWallHit::Setup: what a shot does where it hits
#include "../../core/mem_stack.h"
#include "../../core/platform_windows.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../materials/material.h"
#include "../../materials/textures.h"
#include "../../math/app_math.h"
#include "../../math/core_math.h"
#include "../../object/class.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/noise.h"
#include "../ai/ai_controller.h"
#include "../ai/pattern.h"
#include "../mission/echelon_game_info.h"
#include "../mission/echelon_level_info.h"
#include "../pawn/ai_pawn.h"
#include "echelon_volume.h"
#include "gameplay_object.h"
#include "wall_hit.h"

// FVector::SetSize: gives a vector a length unless it is next to zero. Retail has one copy of it, at 0x5a990.
inline FVector &FVector::SetSize(FLOAT NewSize)
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1e-8) {
        FLOAT Scale = NewSize / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
    }
    return *this;
}

// AEWallHit::Setup: takes the surface that a shot hit, shows what the shot does to it and moves the actor to where its
// sound comes from. The C++ block of the script class declares it.
void AEWallHit::Setup(const AActor *hit, UMaterial *material, const FVector &incidence, UBOOL bOcc)
{
    const BYTE NoSurface = 255;
    const FLOAT EffectInterval = 0.2f;
    const FLOAT WallDistance = 15.0f;
    AEchelonLevelInfo *Info = (AEchelonLevelInfo *)Level;
    UseOcc = bOcc;
    if (hit->bIsPawn) {
        if (hit->bIsNPCPawn && ((AEAIPawn *)hit)->AI && ((AEAIPawn *)hit)->AI->Pattern
            && ((AEAIPawn *)hit)->AI->Pattern->bIsDrone)
            SurfaceType = SURFACE_MetalHard;
        else
            SurfaceType = SURFACE_Human;
    } else if (material == Info->DefaultTexture) {
        SurfaceType = hit->SurfaceType;
    } else {
        SurfaceType = material ? material->SurfaceType : hit->SurfaceType;
    }
    if (SurfaceType == SURFACE_None
        || (SurfaceType == SURFACE_Human && Info && Info->Game && Info->Game->NoBlood)) {
        SurfaceType = NoSurface;
        return;
    }
    FLOAT Chance = 1.0f;
    BYTE bInView = 1;
    bool bFar = GetLevel()->Engine->bMultiplayer ? (!Owner || !Owner->bIsPlayerPawn) : !Owner;
    if (bFar) {
        Chance = 0.0f;
        bInView = 0;
        for (INT i = 0; i < Level->Game->pPlayerList.Num(); i++) {
            APlayerController *Player = Level->Game->pPlayerList(i);
            if (Player) {
                FVector Eye = Player->Location;
                FVector Direction = Location - Eye;
                FLOAT Near = Clamp(1.0f - (Direction.Size() - 100.0f) * (1.0f / 900.0f), 0.0f, 1.0f);
                Direction.Normalize();
                Near += ((Direction | Player->Rotation.Vector()) - 1.0f) * 0.125f;
                if ((Direction | Player->Rotation.Vector()) > 0.0f)
                    bInView = 1;
                Chance = Max(Chance, Near);
            }
        }
        if (GetLevel()->Engine->bMultiplayer)
            Chance *= 0.5f;
    }
    if (appFrand() <= Chance) {
        const FsSurfaceEffectInfo *Effect = Info->RetreiveInfoFromSurface((ESurfaceType)SurfaceType);
        if (Effect->impactClass) {
            FVector Normal = Rotation.Vector();
            FVector Away = Normal * (Normal | (incidence * -1.0f)) * 2.0f + incidence;
            static FLOAT LastTime = 0.0f;
            FLOAT Time = appSeconds();
            if (bInView && Time - LastTime >= EffectInterval) {
                AActor *Impact = XLevel->SpawnActor(Effect->impactClass, NAME_None, Location, Away.Rotation());
                Impact->bIgnoreStasis = 1;
                Impact->bStasis = 0;
                LastTime = Time;
            }
        }
        if (material) {
            FCoords Coords = GMath.UnitCoords / Rotation;
            FCoords Turned(GDefaultVector, -Coords.XAxis, -Coords.YAxis, -Coords.ZAxis);
            Info->AddImpact(Location, incidence.Rotation(), Turned.OrthoRotation(), 0, 0, 0);
        }
        AEVolume *Volume = 0;
        FMemMark Mark(GMem);
        for (FCheckResult *Touched = GetLevel()->Hash->ActorBoxCheck(GMem, Location, FVector(1, 1, 1)); Touched;
             Touched = Touched->Next) {
            AEVolume *Other = Cast<AEVolume>(Touched->Actor);
            if (Other && Other->Encompasses(Location) && (!Volume || Other->Priority > Volume->Priority))
                Volume = Other;
        }
        Mark.Pop();
        if (Volume)
            Volume->EVolCheckExplosive(Location);
    }
    if (hit->bIsGamePlayObject
        && (((AEGameplayObject *)hit)->HitSound.Num() || ((AEGameplayObject *)hit)->ShatterSound)
        && ((AEGameplayObject *)hit)->bDamageable && ((AEGameplayObject *)hit)->HitPoints > 0
        && !((AEGameplayObject *)hit)->PlayShatterOnlyWhenDestroyed) {
        SurfaceType = NoSurface;
        return;
    }
    HitMaterial = material;
    if (SurfaceType == SURFACE_Human || !Owner) {
        SurfaceType = NoSurface;
        return;
    }
    FVector Direction = Location - Owner->Location;
    GetLevel()->FarMoveActor(this, Direction.SetSize(Direction.Size() - WallDistance) + Owner->Location);
    switch (SurfaceType) {
    case SURFACE_Carpet:
    case SURFACE_RoofCanevas:
    case SURFACE_SnowPowder:
    case SURFACE_Grass:
    case SURFACE_Snow:
    case SURFACE_MediumWater:
    case SURFACE_FenceVine:
        dbValue = 50.0f;
        break;
    case SURFACE_Generic:
    case SURFACE_ConcreteHard:
    case SURFACE_ConcreteDirt:
    case SURFACE_WoodHard:
    case SURFACE_WoodBoomy:
    case SURFACE_RoofTile:
    case SURFACE_Scaffolding:
    case SURFACE_WaterPuddle:
    case SURFACE_MetalHard:
    case SURFACE_MetalReverb:
    case SURFACE_MetalSheet:
    case SURFACE_BreakingGlass:
    case SURFACE_Gravel:
    case SURFACE_Sand:
    case SURFACE_FenceMetal:
    case SURFACE_Mud:
    case SURFACE_PlasticSheet:
    case SURFACE_BubbleWrap:
    case SURFACE_None:
    case SURFACE_Plastic:
    case SURFACE_SandBag:
    case SURFACE_Plant:
        dbValue = 100.0f;
        break;
    }
}
