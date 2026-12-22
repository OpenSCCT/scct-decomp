// versus_sbase_gadget_events_link.cpp -- the script events the gadgets send, linked in as context
//
// Never a unit of its own. Retail has these functions out of line at the offsets given, where they
// take some arguments in registers, and their recorded sources are in the
// versus_script_event_*_thunks.cpp files.
#include "versus_sbase_launchers_layout.h"

struct ASGadget_eventLocalMessage_Parms {
    FString Message;
    FLOAT   Time;
};

// FAKEMATCH: the original is ASGadget::eventLocalMessage, 0x1a2f00
__declspec(noinline) void ASGadget::eventLocalMessage(const FString &Message, FLOAT Time)
{
    ASGadget_eventLocalMessage_Parms Parms;
    Parms.Message = Message;
    Parms.Time = Time;
    ProcessEvent(FindFunctionChecked(NAME_LocalMessage, 0), &Parms, 0);
}

struct ASGadGrenLauncher_eventThrowGren_Parms {
    INT      Force;
    FVector  GrOrigin;
    FRotator GrRotation;
    UBOOL    QuickLaunch;
};

// FAKEMATCH: the original is ASGadGrenLauncher::eventThrowGren, 0x1a2e60
__declspec(noinline) void ASGadGrenLauncher::eventThrowGren(INT Force, FVector GrOrigin,
                                                            FRotator GrRotation, UBOOL QuickLaunch)
{
    ASGadGrenLauncher_eventThrowGren_Parms Parms;
    Parms.Force = Force;
    Parms.GrOrigin = GrOrigin;
    Parms.GrRotation = GrRotation;
    Parms.QuickLaunch = QuickLaunch;
    ProcessEvent(FindFunctionChecked(NAME_ThrowGren, 0), &Parms, 0);
}

struct ASGadMultiMinesLauncher_eventSpawnMine_Parms {
    UClass  *MineClass;
    APawn   *P;
    FVector  Loc;
    FRotator Rot;
};

// FAKEMATCH: the original is ASGadMultiMinesLauncher::eventSpawnMine, 0x1a2f90
__declspec(noinline) void ASGadMultiMinesLauncher::eventSpawnMine(UClass *MineClass, APawn *P,
                                                                  FVector Loc, FRotator Rot)
{
    ASGadMultiMinesLauncher_eventSpawnMine_Parms Parms;
    Parms.MineClass = MineClass;
    Parms.P = P;
    Parms.Loc = Loc;
    Parms.Rot = Rot;
    ProcessEvent(FindFunctionChecked(NAME_SpawnMine, 0), &Parms, 0);
}

struct ASGadNoiseEmitter_eventSpawnNoiseEmitter_Parms {
    UClass  *NoiseEmitterClass;
    APawn   *P;
    FVector  Loc;
    FRotator Rot;
    AActor  *HitActor;
};

// FAKEMATCH: the original is ASGadNoiseEmitter::eventSpawnNoiseEmitter, 0x1a2d50
__declspec(noinline) void ASGadNoiseEmitter::eventSpawnNoiseEmitter(
    UClass *NoiseEmitterClass, APawn *P, FVector Loc, FRotator Rot, AActor *HitActor)
{
    ASGadNoiseEmitter_eventSpawnNoiseEmitter_Parms Parms;
    Parms.NoiseEmitterClass = NoiseEmitterClass;
    Parms.P = P;
    Parms.Loc = Loc;
    Parms.Rot = Rot;
    Parms.HitActor = HitActor;
    ProcessEvent(FindFunctionChecked(NAME_SpawnNoiseEmitter, 0), &Parms, 0);
}

struct ASSpyBulletLauncher_eventThrowBullet_Parms {
    FVector GrOrigin;
    FVector GrRotation;
};

// FAKEMATCH: the original is ASSpyBulletLauncher::eventThrowBullet, 0x1a2cf0
__declspec(noinline) void ASSpyBulletLauncher::eventThrowBullet(FVector GrOrigin,
                                                                FVector GrRotation)
{
    ASSpyBulletLauncher_eventThrowBullet_Parms Parms;
    Parms.GrOrigin = GrOrigin;
    Parms.GrRotation = GrRotation;
    ProcessEvent(FindFunctionChecked(NAME_ThrowBullet, 0), &Parms, 0);
}

struct ASGadTazerLauncher_eventDamagePawn_Parms {
    APawn  *Touched;
    APawn  *PawnDef;
    FVector HitLocation;
    FVector StartTrace;
    INT     PillTag;
};

// FAKEMATCH: the original is ASGadTazerLauncher::eventDamagePawn, 0x1a2df0
__declspec(noinline) void ASGadTazerLauncher::eventDamagePawn(APawn *Touched, APawn *PawnDef,
                                                              FVector HitLocation,
                                                              FVector StartTrace, INT PillTag)
{
    ASGadTazerLauncher_eventDamagePawn_Parms Parms;
    Parms.Touched = Touched;
    Parms.PawnDef = PawnDef;
    Parms.HitLocation = HitLocation;
    Parms.StartTrace = StartTrace;
    Parms.PillTag = PillTag;
    ProcessEvent(FindFunctionChecked(NAME_DamagePawn, 0), &Parms, 0);
}

struct ASGadStickyCam_eventSpawnCam_Parms {
    UClass  *CamClass;
    APawn   *P;
    FVector  Loc;
    FRotator Rot;
    INT      NbGasCharge;
    AActor  *HitActor;
};

// FAKEMATCH: the original is ASGadStickyCam::eventSpawnCam, 0x1a2bc0
__declspec(noinline) void ASGadStickyCam::eventSpawnCam(UClass *CamClass, APawn *P, FVector Loc,
                                                        FRotator Rot, INT NbGasCharge,
                                                        AActor *HitActor)
{
    ASGadStickyCam_eventSpawnCam_Parms Parms;
    Parms.CamClass = CamClass;
    Parms.P = P;
    Parms.Loc = Loc;
    Parms.Rot = Rot;
    Parms.NbGasCharge = NbGasCharge;
    Parms.HitActor = HitActor;
    ProcessEvent(FindFunctionChecked(NAME_SpawnCam, 0), &Parms, 0);
}

struct ASBasicGamePlayObject_eventAcceptStickableGPO_Parms {
    UBOOL ReturnValue;
};

// FAKEMATCH: the original is ASBasicGamePlayObject::eventAcceptStickableGPO, 0x1a2dc0
__declspec(noinline) UBOOL ASBasicGamePlayObject::eventAcceptStickableGPO()
{
    ASBasicGamePlayObject_eventAcceptStickableGPO_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_AcceptStickableGPO, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// Scaffolding for the link: further callers of the events, as in retail.
void Driver_GadgetEvents(ASGadget **G, UClass *Class, APawn *P, FVector *V, FRotator *R, AActor *A,
                         FString *Text)
{
    G[0]->eventLocalMessage(Text[0], 1.0f);
    G[1]->eventLocalMessage(Text[1], 2.0f);
    ((ASGadGrenLauncher *)G[2])->eventThrowGren(1, V[0], R[0], 0);
    ((ASGadGrenLauncher *)G[3])->eventThrowGren(2, V[1], R[1], 1);
    ((ASGadMultiMinesLauncher *)G[4])->eventSpawnMine(Class, P, V[0], R[0]);
    ((ASGadMultiMinesLauncher *)G[5])->eventSpawnMine(Class, P, V[1], R[1]);
    ((ASGadNoiseEmitter *)G[6])->eventSpawnNoiseEmitter(Class, P, V[0], R[0], A);
    ((ASGadNoiseEmitter *)G[7])->eventSpawnNoiseEmitter(Class, P, V[1], R[1], A);
    ((ASSpyBulletLauncher *)G[8])->eventThrowBullet(V[0], V[1]);
    ((ASSpyBulletLauncher *)G[9])->eventThrowBullet(V[2], V[3]);
    ((ASGadTazerLauncher *)G[10])->eventDamagePawn(P, P, V[0], V[1], 1);
    ((ASGadTazerLauncher *)G[11])->eventDamagePawn(P, P, V[2], V[3], 2);
    INT Accepts = ((ASBasicGamePlayObject *)A)->eventAcceptStickableGPO();
    ((ASGadStickyCam *)G[12])->eventSpawnCam(Class, P, V[0], R[0], Accepts, A);
    ((ASGadStickyCam *)G[13])->eventSpawnCam(Class, P, V[1], R[1], 2, A);
}
