// key_pad.h -- AEKeyPad
#ifndef CAMPAIGN_GAME_OBJECTS_KEY_PAD_H
#define CAMPAIGN_GAME_OBJECTS_KEY_PAD_H

#include "door_opener.h"
#include "../ingredient_event_names.h"

class AActor;
class AController;
class AEBaseDoor;
class AEGameplayObject;
class AEKeyButton;
class AEKeyPadInteraction;
class AEPlayerController;
class AESwingingDoor;
class APlayerController;
class UMaterial;
class UStaticMesh;
class UTexture;

// EchelonIngredient.EKeyPad: 0x4c4 bytes, 182 virtual functions
class AEKeyPad : public AEDoorOpener {
public:
    TArrayNoInit<AEKeyButton *> KeyButtons;
    TArrayNoInit<AEGameplayObject *> MeshCode;
    AEGameplayObject *dDenied;
    AEGameplayObject *dGranted;
    FStringNoInit AccessCode;
    FLOAT CodeIntensity[6];
    FLOAT FadeOutTimer;
    FName FadeOutJumpLabel;
    AESwingingDoor *LinkedDoor;
    AEGameplayObject *SecDockStation;
    DWORD bButtonFaded : 1;
    DWORD bRunTimer : 1;
    DWORD bNoTimer : 1;
    DWORD bLinkedOnFront : 1;
    DWORD bShowDoorCode : 1;
    FStringNoInit InputedCode;
    INT SelectedButton;
    FLOAT FadeElapsedTime;
    UMaterial *selMaterial;
    AEKeyPad *LinkedLowRes;
    AEKeyPad *LinkedHighRes;
    AEGameplayObject *HighResDock;
    UStaticMesh *HighResMesh;
    UStaticMesh *HighResDockMesh;
    UStaticMesh *DeniedMesh;
    UStaticMesh *GrantedMesh;
    TArrayNoInit<UStaticMesh *> LowResButtonMeshes;
    TArrayNoInit<UStaticMesh *> HighResButtonMeshes;
    TArrayNoInit<UStaticMesh *> HighResTextMeshes;

    virtual ~AEKeyPad() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void Hacked(const eGOMsgEvent &event, AEPlayerController *hacker);
    virtual void DoorClosed();
    virtual void AssignedTo(AEBaseDoor *door);
    virtual void CustomizeViewPosRot(FVector &relPos, FRotator &relRot);
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0,
        UBOOL bCheckLuminosity = 1, INT *NextStep = 0);

    void CreateButton(const FVector &offset, const FString &val);
    void CreateTextMesh();
    UBOOL ProcessAccessCode();
    void GlowSelected();
    void KeyPushed();
    void ClearLetterMesh();
    void Reset();
    void AccessGranted(AController *hacker, UBOOL bRecurse = 1);
    void SwitchLight(const UBOOL &active);
    void ShowDoorCode(APlayerController *pc);
    void HighResFromLowRes(AEKeyPad *lowRes, AEKeyPadInteraction *keypadInt);

    // Functions that scripts call.
    void execShowDoorCode(FFrame &Stack, void *const Result);
    void execSwitchLight(FFrame &Stack, void *const Result);
    void execAccessGranted(FFrame &Stack, void *const Result);
    void execGlowSelected(FFrame &Stack, void *const Result);
    void execClearLetterMesh(FFrame &Stack, void *const Result);
    void execReset(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventPlayOkSound()
    {
        ProcessEvent(FindFunctionChecked(INGREDIENT_PlayOkSound), 0);
    }
    void eventPlayButtonSound()
    {
        ProcessEvent(FindFunctionChecked(INGREDIENT_PlayButtonSound), 0);
    }

    DECLARE_LAZY_CLASS_IN(AEKeyPad, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_KEY_PAD_H
