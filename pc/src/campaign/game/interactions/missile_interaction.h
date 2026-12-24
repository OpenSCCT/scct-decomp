// missile_interaction.h -- AEMissileInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_MISSILE_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_MISSILE_INTERACTION_H

#include "pop_object_interaction.h"

class AController;
class AECruiseMissile;
class AECruiseMissileHead;
class APawn;
class APlayerController;

// EchelonIngredient.EMissileInteraction: 0x2fc bytes, 175 virtual functions
class AEMissileInteraction : public AEPopObjectInteraction {
public:
    AECruiseMissile *Missile;
    AECruiseMissileHead *MissileHead;
    DWORD bInverted : 1;

    virtual ~AEMissileInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    DECLARE_LAZY_CLASS_IN(AEMissileInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_MISSILE_INTERACTION_H
