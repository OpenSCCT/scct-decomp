// surround_speakers.cpp -- AESurroundAmbience: its four speakers and the nearest passage to another zone
// The names come from the class in the scripts and from its native table.

#include "../../actor/level_infos.h"
#include "../../math/app_math.h"
#include "../../script/script_params.h"
#include "../objects/ambiance_splitter.h"
#include "../objects/base_door.h"
#include "../objects/speaker.h"
#include "../objects/surround_ambience.h"

// AESurroundAmbience::execPlayOn4Speakers (0x2e56d0) -- script native. Gives each of the four speakers its sound.
void AESurroundAmbience::execPlayOn4Speakers(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(USound, Sound1);
    P_GET_OBJECT(USound, Sound2);
    P_GET_OBJECT(USound, Sound3);
    P_GET_OBJECT(USound, Sound4);
    P_FINISH;

    Speakers[0]->PlayAndSetVolume(Sound1, 0, 0);
    Speakers[1]->PlayAndSetVolume(Sound2, 0, 0);
    Speakers[2]->PlayAndSetVolume(Sound3, 0, 0);
    Speakers[3]->PlayAndSetVolume(Sound4, 0, 0);
}

// AESurroundAmbience::SetClosestSpeakers (0x2e57d0) -- marks the two speakers nearest to a place 15 m beyond the passage,
// on the far side of it as seen from the zone.
void AESurroundAmbience::SetClosestSpeakers(AEAmbianceSplitter *AS, AEBaseDoor *DM)
{
    INT Closest = 0;
    FLOAT Nearest = 1000000.0f;
    FVector Place;
    if (AS) {
        Place = AS->Location;
        if (AS->SplitterType == 0) {
            if (Region.Zone->Location.X < AS->Location.X)
                Place.X += 1500.0f;
            else
                Place.X -= 1500.0f;
        } else if (AS->SplitterType == 1) {
            if (Region.Zone->Location.Y < AS->Location.Y)
                Place.Y += 1500.0f;
            else
                Place.Y -= 1500.0f;
        } else if (AS->SplitterType == 2) {
            if (Region.Zone->Location.Z < AS->Location.Z)
                Place.Z += 1500.0f;
            else
                Place.Z -= 1500.0f;
        }
    } else if (DM) {
        Place = DM->Location;
        if (DM->SplitterType == 0) {
            if (Region.Zone->Location.X < DM->Location.X)
                Place.X += 1500.0f;
            else
                Place.X -= 1500.0f;
        } else if (DM->SplitterType == 1) {
            if (Region.Zone->Location.Y < DM->Location.Y)
                Place.Y += 1500.0f;
            else
                Place.Y -= 1500.0f;
        } else if (DM->SplitterType == 2) {
            if (Region.Zone->Location.Z < DM->Location.Z)
                Place.Z += 1500.0f;
            else
                Place.Z -= 1500.0f;
        }
    }
    for (INT i = 0; i < 4; i++) {
        Speakers[i]->IsClosest = 0;
        Speakers[i]->CurrDist = (Place - Speakers[i]->Location).Size();
    }
    if (Speakers[0]->CurrDist < Nearest) {
        Closest = 0;
        Nearest = Speakers[0]->CurrDist;
    }
    if (Speakers[1]->CurrDist < Nearest) {
        Closest = 1;
        Nearest = Speakers[1]->CurrDist;
    }
    if (Speakers[2]->CurrDist < Nearest) {
        Closest = 2;
        Nearest = Speakers[2]->CurrDist;
    }
    if (Speakers[3]->CurrDist < Nearest) {
        Closest = 3;
        Nearest = Speakers[3]->CurrDist;
    }
    Speakers[Closest]->IsClosest = 1;
    Nearest = 1000000.0f;
    if (!Speakers[0]->IsClosest && Speakers[0]->CurrDist < Nearest) {
        Closest = 0;
        Nearest = Speakers[0]->CurrDist;
    }
    if (!Speakers[1]->IsClosest && Speakers[1]->CurrDist < Nearest) {
        Closest = 1;
        Nearest = Speakers[1]->CurrDist;
    }
    if (!Speakers[2]->IsClosest && Speakers[2]->CurrDist < Nearest) {
        Closest = 2;
        Nearest = Speakers[2]->CurrDist;
    }
    if (!Speakers[3]->IsClosest && Speakers[3]->CurrDist < Nearest) {
        Closest = 3;
        Nearest = Speakers[3]->CurrDist;
    }
    Speakers[Closest]->IsClosest = 1;
}

// AESurroundAmbience::GetNearestAmbianceSplitter (0x2e5b20) -- the nearest of the doors and splitters that lead out of the
// zone, or none.
AActor *AESurroundAmbience::GetNearestAmbianceSplitter()
{
    AActor *Nearest = 0;
    FVector NearestWay;
    for (INT i = 0; i < RegisteredDoors.Num(); i++) {
        AEBaseDoor *Door = RegisteredDoors(i);
        if (Door) {
            FVector Way = Location - Door->GetClosedPos();
            if (!Nearest || Way.Size() < NearestWay.Size()) {
                Nearest = Door;
                NearestWay = Way;
            }
        }
    }
    for (INT j = 0; j < RegisteredAS.Num(); j++) {
        AEAmbianceSplitter *Splitter = RegisteredAS(j);
        if (Splitter) {
            FVector Way = Location - Splitter->Location;
            if (!Nearest || Way.Size() < NearestWay.Size()) {
                Nearest = Splitter;
                NearestWay = Way;
            }
        }
    }
    return Nearest;
}
