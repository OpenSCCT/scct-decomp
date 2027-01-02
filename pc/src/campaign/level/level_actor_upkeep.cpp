// level_actor_upkeep.cpp -- what the level does for its actors between two frames
#include "../actor/level_infos.h"
#include "../actor/ocean_water_info.h"
#include "../object/class.h"
#include "../softbody/soft_body.h"
#include "../softbody/soft_body_actor.h"
#include "level_actor_upkeep.h"

extern SQWORD GFrameTime;               // 0x111c8b38, counts the frames

// ULevel::FreeActorGeometry: every hundredth frame it frees what the actors that move keep for drawing, when they were
// not drawn for five seconds. The name is invented.
void ULevelUpkeep::FreeActorGeometry()
{
    ALevelInfo *Info = (ALevelInfo *)Actors(0);
    if (GFrameTime % 100 == 0 && Info) {
        for (INT i = 0; i < iFirstDynamicActor; i++) {
            AActor *Actor = Actors(i);
            if (Actor) {
                // The script calls the member a number. The code keeps memory there.
                void *Memory = (void *)Actor->ActorTag;
                if (Memory && Info->TimeSeconds - 5.0f > Actor->LastRenderTime) {
                    GMalloc->Free(Memory);
                    Actor->ActorTag = 0;
                }
            }
        }
    }
}

// ULevel::FreeActorLights: the same for the light of all actors, half a round later. The name is invented.
void ULevelUpkeep::FreeActorLights()
{
    ALevelInfo *Info = (ALevelInfo *)Actors(0);
    if (GFrameTime % 100 == 50 && Info) {
        for (INT i = 0; i < Actors.Num(); i++) {
            AActor *Actor = Actors(i);
            if (Actor) {
                void *Memory = (void *)Actor->LightingTag;
                if (Memory && Actor->LastRenderTime != 0.0f && Info->TimeSeconds - 5.0f > Actor->LastRenderTime) {
                    GMalloc->Free(Memory);
                    Actor->LightingTag = 0;
                }
            }
        }
    }
}

// ULevel::UpdateSoftActors: lets the soft bodies and the oceans among the actors that move make what is drawn of them.
// The name is invented.
void ULevelUpkeep::UpdateSoftActors()
{
    for (INT i = iFirstDynamicActor; i < Actors.Num(); i++) {
        AActor *Actor = Actors(i);
        if (Actor) {
            if (Actor->bIsSoftBody && ((AESoftBodyActor *)Actor)->SoftBody)
                ((AESoftBodyActor *)Actor)->SoftBody->BuildRenderData();
            else if (Actor->IsA(AEOceanWaterInfo::StaticClass()))
                ((AEOceanWaterInfoView *)Actor)->UpdateWaves(0, 0, 0, 0);
        }
    }
}
