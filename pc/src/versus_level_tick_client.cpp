// versus_level_tick_client.cpp -- ULevel::ServerTickClient (0x130730): sends one client the actors
// that matter to it.
#include "versus_level_tick_layout.h"
#include "versus_mem_mark.h"

extern FMemStack GMem;          // the game's memory stack, 0x10c78bb0
extern FLOAT appFrand();

// ULevel::ServerTickClient, 0x130730
INT ULevel::ServerTickClient(UNetConnection *Connection, FLOAT DeltaTime)
{
    INT NumUpdated = 0;
    if (Connection->Actor && Connection->IsNetReady(0) && Connection->State == USOCK_Open
        && Connection->Driver->Time - Connection->LastReceiveTime < 1.5) {
        FMemMark Mark(GMem);
        NetTag++;
        INT NumTemporaries = Connection->SentTemporaries.Num();
        for (INT j = 0; j < NumTemporaries; j++)
            Connection->SentTemporaries(j)->NetTag = NetTag;

        APlayerController *InViewer = Connection->Actor;
        AActor *Viewer = InViewer->GetViewTarget();
        FVector Location = Viewer->Location;
        FRotator Rotation = InViewer->Rotation;
        InViewer->CalcPlayerView(Viewer, Location, Rotation, 0);

        INT NumActors = NetActors.Num();
        FCoords Coords = GMath.UnitCoords / InViewer->Rotation;
        DOUBLE Now = Connection->Driver->Time;
        FLOAT SinceLastRep = Now - Connection->LastRepTime;
        FLOAT MaxTickRate = Engine->GetMaxTickRate();
        AActor **ActorPtr = &NetActors(0);
        for (INT i = 0; i < NumActors; i++, ActorPtr++) {
            AActor *Actor = *ActorPtr;
            if (Actor && Actor->NetTag != NetTag
                && (Actor->bAlwaysRelevant || !Actor->bOnlyRelevantToOwner || Actor->Owner == Viewer
                    || Actor->Owner == InViewer)
                && (Actor->NetUpdateFrequency >= MaxTickRate
                    || SinceLastRep * Actor->NetUpdateFrequency > 1.f)) {
                UActorChannel *Channel = Actor->FindChannel(Connection);
                if (Actor->bOnlyDirtyReplication && Channel && Channel->unk_90 && !Channel->unk_84
                    && !Channel->bActorDirty) {
                    Channel->RelevantTime = NetDriver->Time;
                    continue;
                }

                Actor->NetTag = NetTag;
                if (Channel && !Channel->Actor)
                    continue;
                UBOOL bRelevant = 0;
                if (!Actor->bTearOff
                    && (!Channel || NetDriver->Time - Channel->RelevantTime > 1.0))
                    bRelevant = Actor->IsNetRelevantFor(InViewer, Viewer, Location);
                if (bRelevant
                    || (Channel
                        && NetDriver->Time - Channel->RelevantTime < NetDriver->RelevantTimeout)) {
                    if (!Channel && Connection->PackageMap->ObjectToIndex(Actor->GetClass()) != -1) {
                        Channel = (UActorChannel *)Connection->CreateChannel(CHTYPE_Actor, 1, -1);
                        if (Channel)
                            Channel->SetChannelActor(Actor);
                    }
                    if (Channel) {
                        if (!Connection->IsNetReady(0))
                            break;
                        if (bRelevant)
                            Channel->RelevantTime = NetDriver->Time + 0.5f * appFrand();
                        if (Channel->IsNetReady(0)) {
                            Channel->ReplicateActor();
                            NumUpdated++;
                        }
                        if (!Connection->IsNetReady(0))
                            break;
                    }
                } else if (Channel) {
                    Channel->Close();
                    if (CastToSkeletalMesh(Actor->Mesh))
                        for (INT j = Actor->Attached.Num() - 1; j >= 0; j--) {
                            AActor *Other = Actor->Attached(j);
                            if (Other && !Other->bAlwaysRelevant && Other->AttachmentBone != NAME_None) {
                                UActorChannel *OtherChannel = Other->FindChannel(Connection);
                                if (OtherChannel)
                                    OtherChannel->Close();
                            }
                        }
                }
            }
        }
        Connection->LastRepTime = Connection->Driver->Time;
        Mark.Pop();
    }
    return NumUpdated;
}

// Scaffolding for the link, not part of the unit.
void Driver_130730(ULevel *Level, UNetConnection *Connection, FLOAT DeltaTime)
{
    Level->ServerTickClient(Connection, DeltaTime);
    Level->ServerTickClient(Connection, DeltaTime * 2.f);
}
