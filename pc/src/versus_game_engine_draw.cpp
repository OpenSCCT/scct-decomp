// versus_game_engine_draw.cpp -- UGameEngine::Draw
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#define VERSUS_PLANE_FLOATS_CALLED   // retail calls the copy out of line
#include "versus_game_engine_draw_layout.h"
#include "versus_render_globals.h"

// Cleared at each draw; meaning not established and name invented, RVA 0x3cad6c.

// UGameEngine::Draw
// Draws a viewport: the level through its player's eyes, only the interface when the player is not
// in the current level, or a pass that loads the level's materials and meshes into the card.
void UGameEngine::Draw(UViewport *Viewport, UBOOL bPresent, BYTE *HitData, INT *HitSize)
{
    if (!GIsRunning)
        return;

    AActor *ViewActor = Viewport->Actor;
    FVector ViewLocation;
    ViewLocation.X = ViewActor->Location.X;
    ViewLocation.Y = ViewActor->Location.Y;
    ViewLocation.Z = ViewActor->Location.Z;
    FRotator ViewRotation = ViewActor->Rotation;
    AActor *CameraActor = ViewActor;
    Viewport->Actor->PlayerCalcView(ViewActor, ViewLocation, ViewRotation, 1);
    if (!ViewActor)
        CameraActor = ViewActor = Viewport->Actor;

    if (Viewport->Actor->XLevel != GLevel) {
        if (!Viewport->Canvas || !Viewport->RI)
            return;
        FMatrix &WorldToCamera = Viewport->Actor->RenderWorldToCamera;
        WorldToCamera = FTranslationMatrix(-ViewLocation);
        WorldToCamera *= FInverseRotationMatrix(ViewRotation);
        WorldToCamera *=
            FMatrix(FPlane(0, 0, 1, 0), FPlane(Viewport->unk_a8, 0, 0, 0),
                    FPlane(0, Viewport->AspectRatio, 0, 0), FPlane(0, 0, 0, 1));
        ViewLocation = Viewport->Actor->FixedLocation;
        ViewRotation = Viewport->Actor->FixedRotation;
        Viewport->RI->Clear(1, FColor(0, 0, 0), 1, 1.f, 1, 0);

        FPlayerSceneNode Node(Viewport, &Viewport->RenderTarget, ViewActor, Viewport->Actor,
                              Viewport->Actor->FovAngle);
        Viewport->SceneNode = &Node;
        Viewport->RI->Clear(1, FColor(0, 0, 0, 0), 1, 1.f, 1, -1);
        if (Viewport->Lock(HitData, HitSize)) {
            Viewport->Canvas->Update();
            Viewport->Canvas->pCanvasUtil->Flush();
            if (Viewport->InteractionMaster)
                Viewport->InteractionMaster->MasterProcessPreRender(Viewport->Canvas);
            if (Viewport->InteractionMaster)
                Viewport->InteractionMaster->MasterProcessPostRender(Viewport->Canvas);
            Viewport->Unlock();
            Viewport->Present();
        }
        return;
    }

    GDrawCounter = 0;
    VirtualSlot53();
    BYTE LevelAction = Viewport->Actor->Level->LevelAction;
    if (Viewport->Client->bPrecache)
        Viewport->Actor->Level->LevelAction = LEVACT_Precaching;

    if (Viewport->Client->bPrecache) {
        Viewport->Client->bPrecache = 0;
        Viewport->Actor->Level->eventFillPrecacheMaterialsArray();
        Viewport->Actor->Level->eventFillPrecacheStaticMeshesArray();
        Viewport->Precaching = 1;

        appSeconds();
        if (Viewport->Lock(HitData, HitSize)) {
            FPlayerSceneNode Node(Viewport, &Viewport->RenderTarget, ViewActor, CameraActor,
                                  Viewport->Actor->FovAngle);
            Viewport->SceneNode = &Node;
            Viewport->RI->VirtualSlot21(0);
            Node.Render(Viewport->RI, 1);
            PrecacheStaticMeshes(Viewport);
            Viewport->SceneNode = 0;
            Viewport->Unlock();
        }
        appSeconds();
        if (Viewport->Lock(HitData, HitSize)) {
            FPlayerSceneNode Node(Viewport, &Viewport->RenderTarget, ViewActor, CameraActor,
                                  Viewport->Actor->FovAngle);
            Viewport->SceneNode = &Node;
            Viewport->RI->VirtualSlot21(1);
            Node.Render(Viewport->RI, 1);
            PrecacheMaterials(Viewport);
            Viewport->SceneNode = 0;
            Viewport->Unlock();
            GSceneMem.Exit();
            GSceneMem.Init(32768);
        }
        Viewport->Precaching = 0;
        Viewport->PendingPresent = 0;
    } else if (Viewport->Lock(HitData, HitSize)) {
        if (Viewport->Actor->bFixedCamera) {
            FMatrix &WorldToCamera = Viewport->Actor->RenderWorldToCamera;
            WorldToCamera = FTranslationMatrix(-ViewLocation);
            WorldToCamera *= FInverseRotationMatrix(ViewRotation);
            WorldToCamera *=
                FMatrix(FPlane(0, 0, 1, 0), FPlane(Viewport->unk_a8, 0, 0, 0),
                        FPlane(0, Viewport->AspectRatio, 0, 0), FPlane(0, 0, 0, 1));
            ViewLocation = Viewport->Actor->FixedLocation;
            ViewRotation = Viewport->Actor->FixedRotation;
            CameraActor = Viewport->Actor;
            Viewport->RI->Clear(1, FColor(0, 0, 0), 1, 1.f, 1, 0);
        }

        FPlayerSceneNode Node(Viewport, &Viewport->RenderTarget, ViewActor, CameraActor,
                              Viewport->Actor->FovAngle);
        Viewport->SceneNode = &Node;
        Viewport->UpdateScreenEffects();
        if (Viewport->Actor->RendMap == REN_Thermal)
            Viewport->RI->Clear(1, FColor(0, 0, 0), 1, 1.f, 1, -1);
        else if (Viewport->Actor->RendMap == REN_Emf)
            Viewport->RI->Clear(1, FColor(255, 218, 133), 1, 1.f, 1, -1);
        else
            Viewport->RI->Clear(0, FColor(0, 0, 0), 1, 1.f, 1, -1);
        if (Audio)
            Audio->Update(&Node);
        Node.Render(Viewport->RI, 1);
        Viewport->Canvas->pCanvasUtil->Flush();

        Viewport->Precaching = 1;
        PrecacheStaticMeshes(Viewport);
        PrecacheMaterials(Viewport);
        Viewport->Precaching = 0;
        Viewport->SceneNode = 0;
        Viewport->Unlock();
        Viewport->PendingPresent = bPresent != 0;
    }

    if (Viewport->PendingPresent && !Viewport->Client->bPrecache)
        Viewport->Present();
    Viewport->Actor->Level->LevelAction = LevelAction;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Draw(void *Mem) { Escape(new (Mem) UGameEngine); }
