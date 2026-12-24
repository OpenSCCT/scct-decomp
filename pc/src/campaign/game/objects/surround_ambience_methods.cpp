// surround_ambience_methods.cpp -- AESurroundAmbience: the ambience of a zone from eight speakers
#include "../../level/level.h"
#include "../../object/class.h"
#include "ambiance_splitter.h"
#include "base_door.h"
#include "speaker.h"
#include "surround_ambience.h"

// AESurroundAmbience::PostBeginPlay: overrides the function of AActor. Makes the speakers and
// collects the doors and splitters that let the sound of another zone through.
void AESurroundAmbience::PostBeginPlay()
{
    AActor::PostBeginPlay();
    for (INT i = 0; i < 8; i++) {
        ULevel *SpawnLevel = XLevel;
        Speakers[i] = (AESpeaker *)SpawnLevel->SpawnActor(
            AESpeaker::StaticClass(), NAME_None, GDefaultVector,
                FRotator(0, 0, 0));        Speakers[i]->Owner = this;
    }
    bInit = 0;
    bIgnoreStasis = 1;
    for (INT ActorIndex = 0; ActorIndex < XLevel->Actors.Num(); ActorIndex++) {
        AActor *Actor = XLevel->Actors(ActorIndex);
        AEBaseDoor *Door = Cast<AEBaseDoor>(Actor);
        AEAmbianceSplitter *Splitter = Cast<AEAmbianceSplitter>(Actor);
        if (Door) {
            if (Door->SoundAmbianceSplitter)
                RegisteredDoors.AddItem(Door);
        } else if (Splitter) {
            RegisteredAS.AddItem(Splitter);
        }
    }
}
