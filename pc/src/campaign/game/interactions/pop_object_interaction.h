// pop_object_interaction.h -- AEPopObjectInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_POP_OBJECT_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_POP_OBJECT_INTERACTION_H

#include "interact_object.h"

class AController;
class AEGameplayObject;

// EchelonIngredient.EPopObjectInteraction: 0x2f0 bytes, 175 virtual functions
class AEPopObjectInteraction : public AEInteractObject {
public:
    AController *InteractionController;
    FVector ViewRelativeLocation;
    FRotator ViewRelativeRotation;
    AEGameplayObject *PopObject;
    BYTE PopObjectType;  // eObjectType
    DWORD bNoReturnFromState : 1;

    virtual ~AEPopObjectInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void PostInteract(AController *instigator);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    DECLARE_LAZY_CLASS_IN(AEPopObjectInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_POP_OBJECT_INTERACTION_H
