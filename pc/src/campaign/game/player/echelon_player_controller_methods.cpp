// echelon_player_controller_methods.cpp -- methods of AEPlayerController: looking, pushing, cameras and lights
// Names without a script native of the same name are invented.

#include "../../actor/level_infos.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../camera/player_cam.h"
#include "../interactions/interact_object.h"
#include "../mission/echelon_game_info.h"
#include "../objects/dynamic_light.h"
#include "../objects/hacking_gameplay.h"
#include "../pawn/echelon_pawn.h"
#include "echelon_player_controller.h"

// AEPlayerController::UpdateLookAtState (0x2bc100) -- goes to the state of looking that is wanted. A state
// that looks at something starts at its beginning.
void AEPlayerController::UpdateLookAtState()
{
    if (m_LookatCurState == m_LookatDesiredState)
        return;

    if (m_LookatCurState == 4) {
        if (m_LookatDesiredState == 0)
            lookatcounter = 255;
        if (m_LookatDesiredState == 1)
            m_LookAtSubState = 0;
        if (m_LookatDesiredState == 5)
            m_LookAtSubState = 0;
    }
    if (m_LookatCurState == 5) {
        if (m_LookatDesiredState == 0)
            lookatcounter = 255;
        if (m_LookatDesiredState == 2)
            m_LookAtSubState = 0;
        if (m_LookatDesiredState == 1)
            m_LookAtSubState = 0;
    }
    if (m_LookatCurState == 1) {
        if (m_LookatDesiredState == 0)
            lookatcounter = 255;
        if (m_LookatDesiredState == 2)
            m_LookAtSubState = 0;
        if (m_LookatDesiredState == 5)
            m_LookAtSubState = 0;
    }
    if (m_LookatCurState == 2) {
        if (m_LookatDesiredState == 1)
            m_LookAtSubState = 0;
        if (m_LookatDesiredState == 5)
            m_LookAtSubState = 0;
        if (m_LookatDesiredState == 0)
            lookatcounter = 255;
    }
    if (m_LookatCurState == 0) {
        if (m_LookatDesiredState == 5)
            m_LookAtSubState = 0;
        if (m_LookatDesiredState == 1)
            m_LookAtSubState = 0;
        if (m_LookatDesiredState == 2)
            m_LookAtSubState = 0;
    }
    if (m_LookatCurState == 3) {
        if (m_LookatDesiredState == 1)
            m_LookAtSubState = 0;
        if (m_LookatDesiredState == 5)
            m_LookAtSubState = 0;
        if (m_LookatDesiredState == 2)
            m_LookAtSubState = 0;
        if (m_LookatDesiredState == 0)
            lookatcounter = 255;
    }
    m_LookatCurState = m_LookatDesiredState;
}

// AEPlayerController::LookAtState2 (0x2bc200) -- the second state of looking: it waits for half a second.
void AEPlayerController::LookAtState2()
{
    BYTE bBusy = 0;
    if (m_LookAtSubState == 0) {
        bBusy = 1;
        m_LookAtSubStateCount = 0.0f;
        m_LookAtSubState = 1;
    }
    if (m_LookAtSubState == 1) {
        bBusy = 1;
        m_LookAtSubStateCount += Level->m_dT;
        if (m_LookAtSubStateCount >= 0.5f)
            m_LookAtSubState = 2;
    }
    if (m_LookAtSubState == 2) {
        m_LookAtSubStateCount = 0.0f;
        m_LookatDesiredState = 0;
    } else if (!bBusy) {
        m_LookatDesiredState = 0;
    }
}

// AEPlayerController::CanStandAt (0x2bca30) -- whether the pawn fits at a place and gets there. If so, it is
// where the pawn goes next.
UBOOL AEPlayerController::CanStandAt(const FVector &Place, const FVector &StandExtent, const FVector &Extent)
{
    FVector HitLocation, HitNormal;
    if (EPawn->FastPointCheck(Place, StandExtent, ETT_AsPlayer, 0)
        && !EPawn->TraceCheck(HitLocation, HitNormal, Place, EPawn->Location, Extent, 0, ETT_AsPlayer, 1)) {
        EPawn->m_orientationStart = EPawn->Rotation;
        EPawn->m_orientationEnd = EPawn->Rotation;
        EPawn->m_locationStart = EPawn->Location;
        EPawn->m_locationEnd = Place;
        return 1;
    }
    return 0;
}

// AEPlayerController::TraceBetweenPawns (0x2bcb30) -- what lies between the heads of two pawns.
AActor *AEPlayerController::TraceBetweenPawns(APawn *From, APawn *To, INT TraceType)
{
    if (From && To) {
        FVector Start = From->Location;
        if (From->bIsCrouched)
            Start.Z += 40.0f;
        else
            Start.Z += 70.0f;
        FVector End = To->Location;
        if (To->bIsCrouched)
            End.Z += 40.0f;
        else
            End.Z += 70.0f;
        FVector HitLocation, HitNormal;
        return TraceCheck(HitLocation, HitNormal, End, Start, GDefaultVector, 0, TraceType, 1);
    }
    return 0;
}

// AEPlayerController::IsUsingHighResObject (0x2bce00) -- whether the player works at an object from close by.
UBOOL AEPlayerController::IsUsingHighResObject()
{
    if ((HighResHacking && !HighResHacking->bHidden) || (HighResLockpick && !HighResLockpick->bHidden)
        || (HighResKeypad && !HighResKeypad->bHidden) || (HighResElevator && !HighResElevator->bHidden)
        || (HighResDetonator && !HighResDetonator->bHidden)
        || (HighResCryoTank && !HighResCryoTank->bHidden)
        || (HighResMissileHead && !HighResMissileHead->bHidden) || (HighResCrane && !HighResCrane->bHidden))
        return 1;
    return 0;
}

// AEPlayerController::AbortHacking (0x2bce90) -- tells the object that this player hacks that it is over.
UBOOL AEPlayerController::AbortHacking(AEGameplayObject *Object)
{
    if (HighResHacking && !HighResHacking->bHidden
        && ((AEHackingGameplay *)HighResHacking)->HackedObject == Object) {
        Object->EEVAborted(this);
        return 1;
    }
    return 0;
}

// AEPlayerController::ReleaseInput (0x2bd1b0) -- gives the input back after the last one who stopped it.
void AEPlayerController::ReleaseInput()
{
    if (iStopInputStack > 0) {
        iStopInputStack--;
        if (!iStopInputStack)
            bStopInput = 0;
    }
}

// IsPlaceNearInDirection (0x2bd810) -- whether a place is within a radius of an actor and not behind it.
UBOOL IsPlaceNearInDirection(const FVector &Place, const AActor *Actor, FLOAT Radius, const FVector &Direction)
{
    FVector Offset = Place - Actor->Location;
    Offset.Z = 0.0f;
    FLOAT Dot = Direction | Offset;
    if (Offset.Size2D() < Radius && (Dot >= 0.0f || -Dot < Radius * 0.1f))
        return 1;
    return 0;
}

// OrderPointsAcross (0x2bd8b0) -- puts two points in order from one side of a direction to the other.
void OrderPointsAcross(const FVector *&First, const FVector *&Second, const FVector &Origin, const FVector &Direction)
{
    if (((*First - Origin).SafeNormal() ^ Direction).Z > 0.0f) {
        const FVector *Old = First;
        First = Second;
        Second = Old;
    }
}

// AEPlayerController::GetPushingDir (0x2bd920) -- the direction in which the stick is pushed.
FVector AEPlayerController::GetPushingDir()
{
    return FVector(aForward, aStrafe, 0.0f).SafeNormal();
}

// AEPlayerController::SetObjectLights (0x2be050) -- turns the lights of a kind of object on or off and gives
// them to the object and to everything attached to it.
void AEPlayerController::SetObjectLights(const UBOOL &bOn, const eObjectType &Type, AEGameplayObject *Object)
{
    INT NumLights = 0;
    for (INT i = 0; i < ObjectInfos.Num(); i++) {
        FstObjectInfo &Info = ObjectInfos(i);
        if (Info.ObjectType == Type) {
            Info.ObjectLight->LightType = bOn != 0;
            if (Object) {
                if (bOn) {
                    Info.ObjectLight->SetBase(Object);
                    Info.ObjectLight->SetRelativeLocation(Info.RelativeLocation);
                    Info.ObjectLight->SetRelativeRotation(Info.RelativeRotation);
                } else {
                    Info.ObjectLight->Base = 0;
                }
                Object->PerPixelLightsList[NumLights] = bOn ? Info.ObjectLight : 0;
                for (INT j = 0; j < Object->Attached.Num(); j++) {
                    AActor *Part = Object->Attached(j);
                    if (Part && Part->bIsGamePlayObject)
                        ((AEGameplayObject *)Part)->PerPixelLightsList[NumLights] = bOn ? Info.ObjectLight : 0;
                }
                NumLights++;
            }
        }
    }
}

// AEPlayerController::FindCamera (0x2c3110) -- the camera entry of an owner, or null.
FstCameraInfo *AEPlayerController::FindCamera(AActor *Owner)
{
    for (INT i = 0; i < CamControllers.Num(); i++) {
        FstCameraInfo &Info = CamControllers(i);
        if (Info.Owner == Owner)
            return &Info;
    }
    return 0;
}

// AEPlayerController::ApplyTopCamera (0x2c3140) -- takes the view and the angle of the camera that counts.
void AEPlayerController::ApplyTopCamera()
{
    FstCameraInfo &Camera = CamControllers(CamControllers.Num() - 1);
    RendMap = Camera.RendMap;
    FovAngle = Camera.FOV;
}

// SetPartVisible (0x2c3200) -- shows or hides an object and the meshes attached to it. The rest of what the
// renderer asks for comes from the player's pawn.
void SetPartVisible(AEPlayerController *Controller, AActor *Part, UBOOL bVisible)
{
    Part->bRenderViewport = Controller->EPawn->bRenderViewport;
    Part->bHidden = bVisible ? false : true;
    Part->bRenderAtEndOfFrame = bVisible ? true : false;
    Part->bRemote = Controller->bRemote;
    for (INT i = 0; i < Part->Attached.Num(); i++) {
        AActor *Child = Part->Attached(i);
        if (Child && Child->DrawType == DT_StaticMesh)
            SetPartVisible(Controller, Child, bVisible);
    }
}

// AEPlayerController::GetRelativeLocation (0x2c33a0) -- on which side of a rotation a direction points.
void AEPlayerController::GetRelativeLocation(const FVector &Direction, const FRotator &InRotation,
    INT &relLocation, FLOAT &CosAngle)
{
    FCoords Coords = GMath.UnitCoords / InRotation;
    FVector Front = Coords.XAxis;
    FLOAT Cosine = Front | Direction.SafeNormal();
    CosAngle = Clamp(Cosine, -1.0f, 1.0f);
    if (CosAngle > 0.0)
        relLocation = e_RelativeFront;
    else
        relLocation = e_RelativeBehind;
}

// AEPlayerController::GetHandledObject (0x2cc290) -- the object that the player handles from close by, made of
// a class when there is none.
AEGameplayObject *AEPlayerController::GetHandledObject(const eObjectType &Type, UClass *Class)
{
    AEGameplayObject **Slot = 0;
    switch (Type) {
    case 1:
        Slot = &HighResHacking;
        break;
    case 2:
        Slot = &HighResLockpick;
        break;
    case 3:
        Slot = &HighResKeypad;
        break;
    case 4:
        Slot = &HighResElevator;
        break;
    case 5:
        Slot = &HighResDetonator;
        break;
    case 6:
        Slot = &HighResCryoTank;
        break;
    case 7:
        Slot = &HighResMissileHead;
        break;
    case 8:
        Slot = &HighResCrane;
        break;
    }

    if (!*Slot) {
        *Slot = Cast<AEGameplayObject>(XLevel->SpawnActor(Class, NAME_None, Location, Rotation));
        if (Type > 2 && (*Slot)->Interaction) {
            XLevel->DestroyActor((*Slot)->Interaction);
            (*Slot)->Interaction = 0;
        }
    }
    (*Slot)->Tag = FName(L"GUI", FNAME_Intrinsic);
    ShowHandledObject(Type, 0, 0);
    return *Slot;
}

// AEPlayerController::PopCamera (0x2cef80) -- takes the camera of an owner away.
void AEPlayerController::PopCamera(AActor *Owner)
{
    INT Index = 0;
    for (; Index < CamControllers.Num(); Index++) {
        if (CamControllers(Index).Owner == Owner)
            break;
    }
    if (Index < CamControllers.Num())
        CamControllers.Remove(Index);
    FstCameraInfo &Camera = CamControllers(CamControllers.Num() - 1);
    RendMap = Camera.RendMap;
    FovAngle = Camera.FOV;
}

// AEPlayerController::AddObjectInfo (0x2cf300) -- makes the light of a kind of object that is handled from
// close by.
FstObjectInfo *AEPlayerController::AddObjectInfo(const eObjectType &ObjectType)
{
    FstObjectInfo &Info = ObjectInfos(ObjectInfos.AddZeroed());
    Info.ObjectType = ObjectType;
    Info.ObjectLight = ConstructObject<AEDynamicLight>(AEDynamicLight::StaticClass(), GetOuter());
    Info.ObjectLight->Region = FPointRegion(Level, -1, 0);
    Info.ObjectLight->XLevel = XLevel;
    Info.ObjectLight->Level = (ALevelInfo *)XLevel->Actors(0);
    Info.ObjectLight->bForceLightInclusion = 1;
    Info.ObjectLight->SpotTexture = 0;
    Info.ObjectLight->bEnableSpecular = 1;
    Info.ObjectLight->bRenderAtEndOfFrame = 1;
    return &Info;
}

// AEPlayerController::SetCameraMode (0x2cf700) -- the view of an owner's camera.
void AEPlayerController::SetCameraMode(AActor *Owner, const INT &NewRendMap)
{
    AddCamera(Owner)->RendMap = NewRendMap;
    FstCameraInfo &Camera = CamControllers(CamControllers.Num() - 1);
    RendMap = Camera.RendMap;
    FovAngle = Camera.FOV;
}

// AEPlayerController::SetCameraView (0x2cf740) -- the kind of an owner's camera.
void AEPlayerController::SetCameraView(AActor *Owner, const BYTE &eView)
{
    AddCamera(Owner)->eView = eView;
    FstCameraInfo &Camera = CamControllers(CamControllers.Num() - 1);
    RendMap = Camera.RendMap;
    FovAngle = Camera.FOV;
}

// AEPlayerController::SetCameraFOV (0x2cf780) -- the angle of an owner's camera.
void AEPlayerController::SetCameraFOV(AActor *Owner, const FLOAT &FOV)
{
    AddCamera(Owner)->FOV = FOV;
    FstCameraInfo &Camera = CamControllers(CamControllers.Num() - 1);
    RendMap = Camera.RendMap;
    FovAngle = Camera.FOV;
}
