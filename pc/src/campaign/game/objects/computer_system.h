// computer_system.h -- AEComputerSystem
#ifndef CAMPAIGN_GAME_OBJECTS_COMPUTER_SYSTEM_H
#define CAMPAIGN_GAME_OBJECTS_COMPUTER_SYSTEM_H

#include "gameplay_object.h"

class AEGameplayObject;
class AActor;
class AEGameplayObjectDisplay;
class AEPlayerController;
class APawn;
class APlayerController;
class UComputerAccessComponent;
class UEAdInfoObject;
class UMaterial;
class USound;
class UTexture;

// EchelonIngredient.EComputerSystem.sBootSequence: 0xc bytes
struct FsBootSequence {
    UMaterial *Screen;
    USound *Sound;
    FLOAT Time;
};

// EchelonIngredient.EComputerSystem: 0x460 bytes, 180 virtual functions
class AEComputerSystem : public AEGameplayObject {
public:
    AEGameplayObject *Mouse;
    AEGameplayObjectDisplay *Monitor;
    AEGameplayObject *keyboard;
    FLOAT PowerSaveAfter;
    UMaterial *ScreenSaver;
    TArrayNoInit<FsBootSequence> BootSequences;
    DWORD bNoShutDown : 1;
    DWORD bNoKbrdAnimation : 1;
    DWORD bAlwaysInteractive : 1;
    DWORD bIsLaptop : 1;
    INT ScreenMaterialIndex;
    UMaterial *OffMaterial;
    UMaterial *MalfunctionMaterial;
    DWORD bUseStateAsDamaged : 1;
    TArrayNoInit<AActor *> LinkedObjects;
    TArrayNoInit<UComputerAccessComponent *> NormalAccess;
    TArrayNoInit<UComputerAccessComponent *> SecureAccess;
    UEAdInfoObject *AdSystemData;
    INT CurrentBootSequence;
    DWORD bSecureAccessUnlocked : 1;

    virtual ~AEComputerSystem() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PreBeginPlay();
    virtual void PostScriptDestroyed();
    virtual void CheckForErrors();
    virtual void EEVed(const eEEVActions &action, APlayerController *epc);
    virtual void EEVAborted(APlayerController *epc);
    virtual void Hacked(const eGOMsgEvent &event, AEPlayerController *hacker);
    virtual void SetPower(UBOOL bOn, APawn *pawnInstigator);
    virtual void Destructed();
    virtual void ReplaceActorWithNewActor(AActor *Actor, AActor *NewActor);
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits = 0);
    virtual CAdClientTargetInterface *GetAdSpot();
    virtual void SetAdSpot(const CAdClientTargetInterface *spotPtr);
    virtual bool IsPublicityTarget();
    virtual bool HasAdvertisement();
    virtual void GetDefaultPubTextureName(const TCHAR *&textureName);
    virtual void GetPublicityTargetName(const TCHAR *&targetName);
    virtual void AdvertisementDestroyed();

    // Functions that scripts call.
    void execStopMusics(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEComputerSystem, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_COMPUTER_SYSTEM_H
