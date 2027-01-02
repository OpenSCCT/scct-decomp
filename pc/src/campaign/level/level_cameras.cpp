// level_cameras.cpp -- ULevel: the cameras of the viewports of the editor
#include "../actor/controllers.h"
#include "../core/app_strings.h"
#include "../engine/client.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "level.h"

// ULevel::ReconcileActors: gives every viewport of the editor its camera again. The name is that of Versus.
void ULevel::ReconcileActors()
{
    for (INT i = 0; i < Actors.Num(); i++) {
        if (Actors(i) && Actors(i)->IsA(APlayerController::StaticClass())) {
            if (((APlayerController *)Actors(i))->Player) {
                ((APlayerController *)Actors(i))->Player = 0;
            }
        }
    }
    for (INT i = 0; i < Engine->Client->Viewports.Num(); i++) {
        UViewport *Viewport = Engine->Client->Viewports(i);
        for (INT j = 0; j < Actors.Num(); j++) {
            AActor *Actor = Actors(j);
            if (Actor && Actor->IsA(ACamera::StaticClass()) && !appStricmp(*Actor->Tag, *Viewport->Name)) {
                Viewport->Actor = (APlayerController *)Actor;
                ((APlayerController *)Actor)->Player = Viewport;
                break;
            }
        }
    }
    for (INT i = 0; i < Engine->Client->Viewports.Num(); i++) {
        if (!Engine->Client->Viewports(i)->Actor) {
            SpawnViewActor(Engine->Client->Viewports(i));
        }
    }
    for (INT i = 0; i < Actors.Num(); i++) {
        ACamera *Camera = Cast<ACamera>(Actors(i));
        if (Camera) {
            UViewport *Viewport = Cast<UViewport>(Camera->Player);
            if (Viewport) {
                Camera->ClearFlags(RF_Transactional);
                Viewport->Actor->OrthoZoom = Viewport->SavedOrthoZoom;
                Viewport->Actor->FovAngle = Viewport->SavedFovAngle;
                Viewport->Actor->ShowFlags = Viewport->SavedShowFlags;
                Viewport->Actor->RendMap = Viewport->SavedRendMap;
                Viewport->Actor->Misc1 = Viewport->SavedMisc1;
                Viewport->Actor->Misc2 = Viewport->SavedMisc2;
            } else {
                DestroyActor(Camera);
            }
        }
    }
}
