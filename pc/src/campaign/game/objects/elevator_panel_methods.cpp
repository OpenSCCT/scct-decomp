// elevator_panel_methods.cpp -- AEElevatorPanel: sends the elevator
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../../actor/level_infos.h"
#include "../../actor/movers.h"
#include "../../core/compiled_out_check.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../../sound/audio_subsystem.h"
#include "../interactions/elevator_interaction.h"
#include "base_door.h"
#include "elevator_button.h"
#include "key_button.h"
#include "elevator_panel.h"

// AEElevatorPanel::execRequestElevator: script native. Somebody pushed the button on a floor:
// sends the elevator there.
void AEElevatorPanel::execRequestElevator(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEElevatorButton, Button);
    P_FINISH;
    if (HasPower()) {
        for (INT i = 0; i < Floors.Num(); i++) {
            if (Floors(i).FloorButton && Floors(i).FloorButton == Button) {
                SendElevator(i, 0, 1);
                return;
            }
        }
    }
}

// AEElevatorPanel::CheckDoorEndEvents: the panel stays locked until every door has closed.
void AEElevatorPanel::CheckDoorEndEvents()
{
    if (DoorEndEvents == 0) {
        DoorEndEvents = -1;
        bLocked = 0;
    } else
        bLocked = 1;
}

// AEElevatorPanel::DoorClosed: a door of the elevator closed or the car has arrived. Opens the
// doors of the floor and ties each door to the next one.
void AEElevatorPanel::DoorClosed()
{
    if (DoorEndEvents != -1) {
        DoorEndEvents--;
        CheckDoorEndEvents();
        if (!bLocked && PendingFloor != -1)
            SendElevator(PendingFloor, 1, 0);
        return;
    }

    FElevatorFloor Floor = Floors(SelectedFloor);
    fSelectorTimer = 0.15f;
    UAudioSubsystem *Audio = XLevel->Engine->Audio;
    if (Audio && Floor.FloorSound && !Audio->IsPlaying(this, Floor.FloorSound))
        XLevel->Engine->Audio->PlaySound(this, Floor.FloorSound, 0, 0, 0, 0, 0);
    if (Floor.FakeFloor)
        return;

    eventUpdateDisplays(Floor.FloorNumber);
    if (Floor.FloorButton)
        Floor.FloorButton->eventUnTrigger(this, 0);

    TArrayNoInit<AEBaseDoor *> *CarDoors = &ElevatorDoors;
    if (Floor.UseBackDoors)
        CarDoors = &ElevatorDoorsBack;
    TArrayNoInit<AEBaseDoor *> &Doors = *CarDoors;
    DoorEndEvents = Doors.Num() + Floor.FloorElevatorDoors.Num();
    CheckDoorEndEvents();

    for (INT i = 0; i < Doors.Num(); i++) {
        if (Doors(i)) {
            if (i + 1 != Doors.Num())
                Doors(i)->LinkedDoor = ElevatorDoors(i + 1);
            else if (Floor.FloorElevatorDoors.Num() > 0)
                Doors(i)->LinkedDoor = Floor.FloorElevatorDoors(0);
        }
    }
    for (INT j = 0; j < Floor.FloorElevatorDoors.Num(); j++) {
        if (Floor.FloorElevatorDoors(j)) {
            if (j + 1 != Floor.FloorElevatorDoors.Num())
                Floor.FloorElevatorDoors(j)->LinkedDoor = Floor.FloorElevatorDoors(j + 1);
            else if (Doors.Num() > 0)
                Floor.FloorElevatorDoors(j)->LinkedDoor = Doors(0);
        }
    }

    for (INT k = 0; k < Doors.Num(); k++) {
        if (Doors(k))
            Doors(k)->eventTrigger(this, 0, NAME_None);
    }
    for (INT l = 0; l < Floor.FloorElevatorDoors.Num(); l++) {
        if (Floor.FloorElevatorDoors(l))
            Floor.FloorElevatorDoors(l)->eventTrigger(this, 0, NAME_None);
    }
}

// AEElevatorPanel::SendElevator: sends the car to a floor. While the doors move the floor waits.
void AEElevatorPanel::SendElevator(INT sentFloor, UBOOL automatic, UBOOL fromOutside)
{
    if (!Elevator)
        return;

    PendingFloor = -1;
    if (!fromOutside) {
        AEElevatorInteraction *Panel = Cast<AEElevatorInteraction>(Interaction);
        if (!automatic && Panel && Panel->InteractionController
                && Panel->InteractionController->bIsPlayer)
            Interaction->PostInteract(Panel->InteractionController);
    }

    if (SelectedFloor == sentFloor
        && Elevator->BasePos + Floors(SelectedFloor).SavedKeyPosition == Elevator->Location) {
        DoorEndEvents = -1;
        DoorClosed();
        return;
    }
    if (bLocked) {
        PendingFloor = sentFloor;
        return;
    }

    PreviousFloor = SelectedFloor;
    InterpolatingFloor = Floors(PreviousFloor).FloorNumber;
    SelectedFloor = sentFloor;
    StartTime = Level->TimeSeconds;
    TimeBetweenEachFloor =
        Elevator->MoveTime / Abs(Floors(SelectedFloor).FloorNumber - Floors(
            PreviousFloor).FloorNumber);
    Elevator->KeyPos[1] = Floors(SelectedFloor).SavedKeyPosition;
    Elevator->eventTrigger(this, 0, NAME_None);
    bLocked = 1;
}

// AEElevatorPanel::InitAll: takes the elevator and its doors into service and finds the floor where
// the car stands.
void AEElevatorPanel::InitAll()
{
    if (!Elevator)
        return;

    static FName TriggerControl(L"TriggerControl", FNAME_Intrinsic);
    Elevator->bNoLooping = 1;
    Elevator->InitialState = TriggerControl;
    Elevator->MoverEncroachType = 3;
    if (!Base)
        SetBase(Elevator);
    SelectedFloor = -1;

    for (INT i = 0; i < ElevatorDoors.Num(); i++) {
        AEBaseDoor *Door = ElevatorDoors(i);
        if (Door) {
            if (!Door->Base)
                Door->SetBase(Elevator);
            Door->eLocked = eSide_Both;
        }
    }
    for (INT j = 0; j < ElevatorDoorsBack.Num(); j++) {
        AEBaseDoor *Door = ElevatorDoorsBack(j);
        if (Door) {
            if (!Door->Base)
                Door->SetBase(Elevator);
            Door->eLocked = eSide_Both;
        }
    }
    for (INT k = 0; k < Floors.Num(); k++) {
        FElevatorFloor &Floor = Floors(k);
        Floor.SavedKeyPosition = Elevator->KeyPos[Floor.ElevatorKeyNum];
        if (Elevator->KeyNum == Floor.ElevatorKeyNum)
            SelectedFloor = k;
        if (Floor.FloorButton)
            Floor.FloorButton->ControllerPanel = this;
        for (INT l = 0; l < Floor.FloorElevatorDoors.Num(); l++) {
            if (Floor.FloorElevatorDoors(l))
                Floor.FloorElevatorDoors(l)->eLocked = eSide_Both;
        }
    }

    PendingFloor = -1;
    OriginalMoveTime = Elevator->MoveTime;
    eventUpdateDisplays(Floors(SelectedFloor).FloorNumber);
    CheckDoorEndEvents();
}

// AEElevatorPanel::CreateKey: puts a key on the panel. val says what the key does (eElevatorKeys).
void AEElevatorPanel::CreateKey(const BYTE &val)
{
    AEKeyButton *Button = Cast<AEKeyButton>(XLevel->SpawnActor(
        AEKeyButton::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, this));
    Button->SetStaticMesh(LowResButtonMeshes(val));
    Button->eventSetRelativeOffset(GDefaultVector);
    Button->ByteValue = val;
    memcpy(Button->PerPixelLightsList, PerPixelLightsList, sizeof(PerPixelLightsList));
    KeyButtons.AddItem(Button);
}

// AEElevatorPanel::CreateTextMesh: makes the two digits of the display, empty at first.
void AEElevatorPanel::CreateTextMesh()
{
    for (INT i = 0; i < 2; i++) {
        check(XLevel);
        FVector Offset(0.15f, i * 1.8f - 3.0f, 8.4f);
        AEGameplayObject *Mesh = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
        Mesh->SetCollision(0);
        Mesh->SetBase(this);
        Mesh->SetStaticMesh(0);
        Mesh->SetRelativeLocation(Offset);
        Mesh->SetDrawScale(3.0f);
        Mesh->HeatIntensity = 0.5f;
        MeshCode.AddItem(Mesh);
    }
}

// AEElevatorPanel::CreateSelectors: makes the frame of each key, once.
void AEElevatorPanel::CreateSelectors()
{
    if (KeySelectors.Num())
        return;

    for (INT i = 0; i < KeyButtons.Num(); i++) {
        check(XLevel);
        AEGameplayObject *Selector = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, this));
        Selector->SetCollision(0);
        Selector->SetStaticMesh(0);
        Selector->SetBase(this);
        if (LinkedHighRes)
            Selector->SetDrawScale(0.177f);
        KeySelectors.AddItem(Selector);
    }
}

// AEElevatorPanel::UpdateSelectors: shows the frame around the selected key, or none at all.
void AEElevatorPanel::UpdateSelectors(const UBOOL &bClearAll)
{
    for (INT i = 0; i < KeySelectors.Num(); i++) {
        AEGameplayObject *Selector = KeySelectors(i);
        Selector->SetStaticMesh(!bClearAll && i == SelectedButton ? HighResButtonSelMeshes(i) : 0);
    }
}

// AEElevatorPanel::KeyPushed: does what the selected key says.
void AEElevatorPanel::KeyPushed()
{
    if (SelectedButton < 0 || SelectedButton >= KeyButtons.Num())
        return;

    if (LinkedHighRes) {
        LinkedHighRes->SelectedButton = SelectedButton;
        LinkedHighRes->KeyPushed();
    }
    if (!HasPower())
        return;

    static FName s_Use(L"s_Use", FNAME_Intrinsic);
    if (LinkedHighRes)
        GotoState(s_Use);

    AEKeyButton *Button = KeyButtons(SelectedButton);
    Button->eventPush(1);
    UpdateSelectors(0);
    switch (Button->ByteValue) {
    case ELVKEYS_ExUp:
        if (SelectedFloor != Floors.Num() - 1) {
            SendElevator(Floors.Num() - 1, 0, 0);
            return;
        }
        break;
    case ELVKEYS_Up:
        if (SelectedFloor < Floors.Num() - 1) {
            SendElevator(SelectedFloor + 1, 0, 0);
            return;
        }
        break;
    case ELVKEYS_Open:
        SendElevator(SelectedFloor, 0, 0);
        break;
    case ELVKEYS_Down:
        if (SelectedFloor > 0) {
            SendElevator(SelectedFloor - 1, 0, 0);
            return;
        }
        break;
    case ELVKEYS_ExDown:
        if (SelectedFloor != 0) {
            SendElevator(0, 0, 0);
            return;
        }
        break;
    default:
        return;
    }
    fSelectorTimer = 0.15f;
}

// AEElevatorPanel::Tick: overrides the function of AEGameplayObject. Takes the frame away after a
// moment and counts the floors that the car passes.
UBOOL AEElevatorPanel::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;

    if (fSelectorTimer > 0 && LinkedHighRes) {
        fSelectorTimer -= DeltaTime;
        if (fSelectorTimer <= 0) {
            fSelectorTimer = 0;
            UpdateSelectors(1);
            LinkedHighRes->UpdateSelectors(1);
        }
    }
    if (!Elevator || !Elevator->bInterpolating)
        return 0;

    if (Level->TimeSeconds - StartTime >= TimeBetweenEachFloor) {
        StartTime += TimeBetweenEachFloor;
        if (Floors(PreviousFloor).FloorNumber < Floors(SelectedFloor).FloorNumber)
            InterpolatingFloor++;
        else
            InterpolatingFloor--;
        eventUpdateDisplays(InterpolatingFloor);
    }
    return 1;
}

// AEElevatorPanel::GlowSelected: lights the selected key and gives the keys and the letters the
// look of the panel.
void AEElevatorPanel::GlowSelected()
{
    if (LinkedHighRes) {
        LinkedHighRes->SelectedButton = SelectedButton;
        LinkedHighRes->GlowSelected();
        return;
    }

    for (INT i = 0; i < KeyButtons.Num(); i++) {
        AEKeyButton *Button = KeyButtons(i);
        Button->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
        Button->bSpecialLit = bSpecialLit;
        Button->AmbientGlow = AmbientGlow;
        Button->Skins.Empty();
    }
    if (SelectedButton != -1) {
        check(SelectedButton < KeyButtons.Num());
        AEKeyButton *Button = KeyButtons(SelectedButton);
        Button->AmbientGlow *= 2;
        Button->Skins.AddItem(selMaterial);
    }
    for (INT j = 0; j < MeshCode.Num(); j++)
        MeshCode(j)->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
}

// AEElevatorPanel::PostScriptDestroyed: overrides the function of AEGameplayObject. The letters and
// the keys go with the panel.
void AEElevatorPanel::PostScriptDestroyed()
{
    AEGameplayObject::PostScriptDestroyed();
    for (INT i = 0; i < MeshCode.Num(); i++) {
        if (MeshCode(i))
            XLevel->DestroyActor(MeshCode(i));
    }
    for (INT j = 0; j < KeyButtons.Num(); j++) {
        if (KeyButtons(j))
            XLevel->DestroyActor(KeyButtons(j));
    }
}

// AEElevatorPanel::CustomizeViewPosRot: overrides the function of AEGameplayObject. Where the
// camera stands on a split screen.
void AEElevatorPanel::CustomizeViewPosRot(FVector &relPos, FRotator &relRot)
{
    if (XLevel->Engine->bMultiplayer && !XLevel->Engine->bOnline) {
        relPos = FVector(201.6f, -23.25f, 0);
        relRot = FRotator(-300, 30500, 0);
    }
}
