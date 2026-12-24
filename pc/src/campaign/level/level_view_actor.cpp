// level_view_actor.cpp -- ULevel::SpawnViewActor
#include "../actor/controllers.h"
#include "../actor/player_input.h"
#include "../engine/viewport.h"
#include "../object/class.h"
#include "level.h"

// ULevel::SpawnViewActor
//
// Gives a viewport of the editor the camera that carries its name, or makes one.
void ULevel::SpawnViewActor(UViewport *Viewport)
{
    for (INT i = 0; i < Actors.Num(); i++) {
        ACamera *Camera = Cast<ACamera>(Actors(i));
        if (Camera && !Camera->Player && Viewport->GetFName() == Camera->Tag) {
            Viewport->Actor = Camera;
            break;
        }
    }
    if (!Viewport->Actor) {
        ACamera *Camera = (ACamera *)SpawnActor(ACamera::StaticClass(), NAME_None, FVector(-500.0f, -300.0f, 300.0f),
                                                FRotator(0, 0, 0), 0, 1);
        Viewport->Actor = Camera;
        Camera->ViewTarget = Camera;
        Camera->Tag = Viewport->GetFName();
    }
    if (!Viewport->Actor->PlayerInput) {
        Viewport->Actor->PlayerInput = Cast<UPlayerInput>(
            UObject::StaticConstructObject(UPlayerInput::StaticClass(), Viewport->Actor));
    }
    Viewport->Actor->SetFlags(RF_NotForClient | RF_NotForServer);
    Viewport->Actor->ClearFlags(RF_Transactional);
    Viewport->Actor->Player = Viewport;
    Viewport->Actor->ShowFlags = 0x3063444d;
    Viewport->Actor->RendMap = 5;
    Viewport->Actor->SetZone(0, 1);
}
