// level_loading.cpp -- ULevel: what is left to do when a level was read from its package
#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "../core/app_text.h"
#include "../engine/client.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../engine/resource_streamers.h"
#include "../engine/streamer.h"
#include "../object/object_iterator.h"
#include "../engine/viewport.h"
#include "../engine/weather.h"
#include "../render/vertex_streams.h"
#include "level.h"

extern UModel *GCachedModel;            // 0x111fa298, the model whose nodes have cache identifiers; name invented
extern INT GCacheCount1;                // 0x111c21e8, the names of these three are invented
extern INT GCacheCount2;                // 0x111c21ec
extern BYTE GCacheTable[0x10000];       // 0x111b21e8

// ULevel::RememberActors: keeps where the viewports of the editor look and takes their cameras away
void ULevel::RememberActors()
{
    if (Engine->Client) {
        for (INT i = 0; i < Engine->Client->Viewports.Num(); i++) {
            UViewport *Viewport = Engine->Client->Viewports(i);
            APlayerController *Camera = Viewport->Actor;
            Viewport->SavedOrthoZoom = Camera->OrthoZoom;
            Viewport->SavedFovAngle = Camera->FovAngle;
            Viewport->SavedShowFlags = Camera->ShowFlags;
            Viewport->SavedRendMap = Camera->RendMap;
            Viewport->SavedMisc1 = Camera->Misc1;
            Viewport->SavedMisc2 = Camera->Misc2;
            Viewport->Actor = 0;
        }
    }
}

// SerializeMeshStreamer: stores what the streamer of the static meshes knows. The name is invented.
void SerializeMeshStreamer(FArchive &Ar, INT Option)
{
    GetMeshStreamer()->Serialize(Ar, Option, 0);
}

// SerializeTextureStreamer: stores what the streamer of the textures knows. The name is invented.
void SerializeTextureStreamer(FArchive &Ar, INT Option)
{
    GetTextureStreamer()->Serialize(Ar, Option, 0);
}

// ULevel::PostLoad: names the level to its actors and fills the lists that no package holds
void ULevel::PostLoad()
{
    ULevelBase::PostLoad();
    for (TObjectIterator<AActor> It; It; ++It) {
        if (It->GetOuter() == GetOuter()) {
            APlayerController *Controller = Cast<APlayerController>(*It);
            if (!Controller || !(Controller->ShowFlags & 0x100)) {
                It->XLevel = this;
            }
        }
    }
    if (!GSaveCacheIds) {
        for (INT i = 0; i < Actors.Num(); i++) {
            if (Actors(i)) {
                Actors(i)->ClearRenderData();
            }
        }
    }
    if (GetLevelInfo()->Streamer) {
        GetLevelInfo()->Streamer->Forget(this);
        if (!GIsEditor) {
            GetLevelInfo()->Streamer->Restart();
        }
    }
    ListTerrains();
    ListOceans();
    ListRainActors();
    UpdateZoneSets(0, 0, 0);
}

// ULevel::Serialize
void ULevel::Serialize(FArchive &Ar)
{
    ULevelBase::Serialize(Ar);
    FLOAT ApproxTime = TimeSeconds;
    if (!GSaveCacheIds) {
        Ar << *(UObject **)&Model;
    } else {
        for (INT i = 0; i < GCachedModel->Nodes.Num(); i++) {
            Ar << GCachedModel->Nodes(i).unk_7c;
        }
        if (GSaveCacheIds) {
            Ar << GCacheCount1;
            Ar << GCacheCount2;
            Ar.Serialize(GCacheTable, sizeof(GCacheTable));
        }
        Ar.Serialize(unk_39ac, sizeof(unk_39ac));
    }
    Ar << ApproxTime;
    Ar << *(UObject **)&FirstDeleted;
    for (INT i = 0; i < 16; i++) {
        Ar << unk_84[i];
    }
    Ar << unk_cc;
    if (Model && !Ar.IsTrans()) {
        Ar.Preload(Model);
    }
    Ar << Tree;
    if ((Ar.IsLoading() || Ar.IsSaving()) && !Ar.IsTrans()) {
        if (Ar.IsSaving() && GIsEditor && !StaticActorTree.Root && Engine) {
            BuildStaticActorTree();
        }
        Ar << StaticActorTree;
    }
    if (GSaveCacheIds) {
        Ar << unk_39bc;
        Ar << unk_39b8;
        Ar << unk_39b4;
    }
    if ((Ar.IsLoading() || Ar.IsSaving()) && Ar.GetPackageVer() >= 61) {
        UBOOL bTextures = 0;
        UBOOL bMeshes = 0;
        if (Ar.IsSaving()) {
            bTextures = GetLevelInfo()->StreamsTextures();
            bMeshes = GetLevelInfo()->StreamsMeshes();
        }
        Ar << bTextures;
        Ar << bMeshes;
        if (bTextures) {
            GetTextureStreamer()->Serialize(Ar, 0, 0);
        }
        if (bMeshes) {
            GetMeshStreamer()->Serialize(Ar, 0, 0);
        }
    }
    if (Ar.GetPackageVer() >= 65) {
        Ar << unk_39a8;
    }
    if (Ar.GetPackageVer() >= 75) {
        Ar << Weathers;
    }
}
