// cubemap_builder.cpp -- takes the pictures for the cubemaps of a level
#include "cubemap_builder.h"
#include "../actor/controllers.h"
#include "../core/compiled_out_check.h"
#include "../core/feedback_context.h"
#include "../d3d/d3d_render_interface.h"
#include "../engine/client.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../input/input.h"
#include "../level/level.h"
#include "../level/model.h"
#include "cubemap_scene_nodes.h"
#include "render_device.h"

// FCubemapBuilder::RenderFace: draws what one face sees and copies it to a texture
void FCubemapBuilder::RenderFace(ACubemapSampleInfo *Sample, UTexture *Picture, INT Face)
{
    INT OldSizeX = Viewport->SizeX;
    INT OldSizeY = Viewport->SizeY;
    Viewport->SizeX = Picture->UClamp;
    Viewport->SizeY = Picture->VClamp;
    if (Viewport->Lock(0, 0)) {
        TArray<FColor> Pixels(Picture->UClamp * Picture->VClamp);
        UBOOL OldIsEditor = GIsEditor;
        GIsEditor = 0;
        ((FD3DRenderInterface *)Viewport->RI)->VirtualSlot78();
        ((FD3DRenderInterface *)Viewport->RI)->VirtualSlot79(Viewport->SizeX, Viewport->SizeY);
        FCubemapFaceSceneNode SceneNode(Viewport, Sample, Picture, FaceRotations[Face]);
        SceneNode.Render(Viewport->RI, 1, Viewport->Actor->bRemote);
        GIsEditor = OldIsEditor;
        Viewport->Unlock();
        Viewport->RenDev->ReadPixels(Viewport, &Pixels(0));
        FMipmap &Mip = Picture->Mips(0);
        Mip.DataArray.Load();
        if (Mip.DataArray.ArrayNum)
            appMemcpy(Mip.DataArray.Data, &Pixels(0),
                      Viewport->SizeX * Viewport->SizeY * sizeof(FColor));
    }
    Viewport->SizeX = OldSizeX;
    Viewport->SizeY = OldSizeY;
}

// FindNearestCubemapSample: the cubemap sample that lies nearest to an actor, if asked only among
// those of its zone. The name is invented.
ACubemapSampleInfo *FindNearestCubemapSample(AActor *Actor, bool bSameZone)
{
    ACubemapSampleInfo *Nearest = 0;
    FLOAT NearestDistance = 3.402823466e+38f;
    INT Count = Actor->XLevel->Actors.ArrayNum;
    for (INT i = 0; i < Count; i++) {
        AActor *Other = Actor->XLevel->Actors(i);
        if (Other && (!bSameZone || Other->Region.ZoneNumber == Actor->Region.ZoneNumber)) {
            ACubemapSampleInfo *Sample = Cast<ACubemapSampleInfo>(Other);
            if (Sample) {
                FLOAT Distance = (Actor->Location - Sample->Location).SizeSquared();
                if (Distance < NearestDistance || !Nearest) {
                    NearestDistance = Distance;
                    Nearest = Sample;
                }
            }
        }
    }
    return Nearest;
}

// UModel::VirtualSlot32: builds the cubemaps of all samples in the level of an actor. The shared
// header gives the parameters as numbers: the first one is the actor.
void UModel::VirtualSlot32(INT Option1, INT Option2)
{
    AActor *Actor = (AActor *)Option1;
    check(Actor);
    for (INT i = 0; i < Actor->XLevel->Actors.ArrayNum; i++) {
        ACubemapSampleInfo *Sample = Cast<ACubemapSampleInfo>(Actor->XLevel->Actors(i));
        if (Sample && !Sample->SkipFromCubemapRebuild)
            FCubemapBuilder Builder(Actor->XLevel, this, Sample);
    }
}
