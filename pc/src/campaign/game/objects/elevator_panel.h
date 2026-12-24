// elevator_panel.h -- AEElevatorPanel
#ifndef CAMPAIGN_GAME_OBJECTS_ELEVATOR_PANEL_H
#define CAMPAIGN_GAME_OBJECTS_ELEVATOR_PANEL_H

#include "gameplay_object.h"
#include "../ingredient_event_names.h"

class AEGameplayObject;
class AEBaseDoor;
class AEElevatorButton;
class AEElevatorDisplay;
class AEKeyButton;
class AMover;
class UMaterial;
class USound;
class UStaticMesh;
class UTexture;

enum eElevatorKeys {
    ELVKEYS_ExUp,
    ELVKEYS_Up,
    ELVKEYS_Open,
    ELVKEYS_Down,
    ELVKEYS_ExDown,
};

// EchelonIngredient.EElevatorPanel.ElevatorFloor: 0x2c bytes
struct FElevatorFloor {
    INT FloorNumber;
    INT ElevatorKeyNum;
    FVector SavedKeyPosition;
    TArray<AEBaseDoor *> FloorElevatorDoors;
    AEElevatorButton *FloorButton;
    DWORD UseBackDoors : 1;
    DWORD FakeFloor : 1;
    USound *FloorSound;
};

// EchelonIngredient.EElevatorPanel: 0x4b0 bytes, 180 virtual functions
class AEElevatorPanel : public AEGameplayObject {
public:
    AMover *Elevator;
    TArrayNoInit<AEBaseDoor *> ElevatorDoors;
    TArrayNoInit<AEBaseDoor *> ElevatorDoorsBack;
    TArrayNoInit<FElevatorFloor> Floors;
    TArrayNoInit<AEElevatorDisplay *> Displays;
    INT PendingFloor;
    INT SelectedFloor;
    TArrayNoInit<AEKeyButton *> KeyButtons;
    TArrayNoInit<AEGameplayObject *> MeshCode;
    TArrayNoInit<AEGameplayObject *> KeySelectors;
    INT SelectedButton;
    INT DoorEndEvents;
    DWORD bCanPushButton : 1;
    DWORD bLocked : 1;
    UMaterial *selMaterial;
    AEElevatorPanel *LinkedHighRes;
    UStaticMesh *HighResMesh;
    TArrayNoInit<UStaticMesh *> LowResButtonMeshes;
    TArrayNoInit<UStaticMesh *> HighResButtonMeshes;
    TArrayNoInit<UStaticMesh *> HighResButtonSelMeshes;
    FLOAT TimeBetweenEachFloor;
    FLOAT StartTime;
    FLOAT fSelectorTimer;
    INT PreviousFloor;
    INT InterpolatingFloor;
    FLOAT OriginalMoveTime;

    virtual ~AEElevatorPanel() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void CheckForErrors();
    virtual void CustomizeViewPosRot(FVector &relPos, FRotator &relRot);
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits = 0);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);

    void InitAll();
    void CreateKey(const BYTE &val);
    void CreateTextMesh();
    void CreateSelectors();
    void CheckDoorEndEvents();
    void DoorClosed();
    void SendElevator(INT sentFloor, UBOOL automatic = 0, UBOOL fromOutside = 0);
    void KeyPushed();
    void GlowSelected();
    void UpdateSelectors(const UBOOL &bClearAll = 0);
    void FadeSelector();
    void LinkHighRes(AEElevatorPanel *highRes);

    // Functions that scripts call.
    void execRequestElevator(FFrame &Stack, void *const Result);
    void execSendElevator(FFrame &Stack, void *const Result);
    void execDoorClosed(FFrame &Stack, void *const Result);
    void execKeyPushed(FFrame &Stack, void *const Result);
    void execGlowSelected(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventUpdateDisplays(INT FloorNumber)
    {
        struct {
            INT FloorNumber;
        } Parms;
        Parms.FloorNumber = FloorNumber;
        ProcessEvent(FindFunctionChecked(INGREDIENT_UpdateDisplays), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AEElevatorPanel, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_ELEVATOR_PANEL_H
