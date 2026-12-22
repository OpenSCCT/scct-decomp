// versus_actor_check_noise.cpp -- who hears a noise that a pawn makes
#define ACTOR_MEMBERS void CheckNoiseHearing(FLOAT Loudness);
#define CONTROLLER_MEMBERS                                                                  \
    UBOOL IsProbing(FName ProbeName);                                                       \
    void eventHearNoise(FLOAT Loudness, AActor *NoiseMaker);
#include "versus_controller_layout.h"

// The end of Engine.Level that this function reads.
class ULevelTime : public ULevel {
public:
    BYTE   unk_38[0x190 - 0x38];
    DOUBLE TimeSeconds;             // +0x190
};

// Slot 25 of an actor, which the shared layout has no name for. The name is invented.
class AActorSlots {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual UBOOL IsPlayer();       // +0x64
};
inline UBOOL IsPlayer(APawn *Pawn) { return ((AActorSlots *)Pawn)->IsPlayer(); }

// AActor::CheckNoiseHearing: a pawn remembers its last two noises. One that is not much louder
// than a fresh one from the same place goes unheard.
void AActor::CheckNoiseHearing(FLOAT Loudness)
{
    if (!Instigator || !Instigator->Controller)
        return;

    FLOAT CurrentTime = ((ULevelTime *)GetLevel())->TimeSeconds;
    if (Instigator->noise1time > CurrentTime - 0.2f
            && (Instigator->noise1spot - Location).SizeSquared() < 2500.f
            && Instigator->noise1loudness >= 0.9f * Loudness)
        return;
    if (Instigator->noise2time > CurrentTime - 0.2f
            && (Instigator->noise2spot - Location).SizeSquared() < 2500.f
            && Instigator->noise2loudness >= 0.9f * Loudness)
        return;

    if (Instigator->noise1time < CurrentTime - 0.18f) {
        Instigator->noise1time = CurrentTime;
        Instigator->noise1spot = Location;
        Instigator->noise1loudness = Loudness;
    } else if (Instigator->noise2time < CurrentTime - 0.18f) {
        Instigator->noise2time = CurrentTime;
        Instigator->noise2spot = Location;
        Instigator->noise2loudness = Loudness;
    } else if ((Instigator->noise1spot - Location).SizeSquared() < 2500.f
               && Instigator->noise1loudness <= Loudness) {
        Instigator->noise1time = CurrentTime;
        Instigator->noise1spot = Location;
        Instigator->noise1loudness = Loudness;
    } else if (Instigator->noise2loudness <= Loudness) {
        Instigator->noise1time = CurrentTime;
        Instigator->noise1spot = Location;
        Instigator->noise1loudness = Loudness;
    }

    // Without a player on either side only controllers with the same tag hear it.
    if (!IsPlayer(Instigator)
            && (!Instigator->Controller->Enemy || !IsPlayer(Instigator->Controller->Enemy))) {
        for (AController *C = Level->ControllerList; C; C = C->nextController)
            if (C->Pawn != Instigator && C->IsProbing(NAME_HearNoise) && C->Tag == Tag)
                C->eventHearNoise(Loudness, this);
        return;
    }

    for (AController *P = Level->ControllerList; P; P = P->nextController)
        if (P->Pawn != Instigator && P->IsProbing(NAME_HearNoise))
            P->eventHearNoise(Loudness, this);
}

// Scaffolding for the link, not part of the unit.
void Driver_f1a50(AActor *A, AActor *B, FLOAT Loudness)
{
    A->CheckNoiseHearing(Loudness);
    B->CheckNoiseHearing(1.f);
}
