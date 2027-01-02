// sra_props.h -- the scenes with an object: electrostatic shocks, things to kick and to pick up
#ifndef CAMPAIGN_GAME_AI_SRA_PROPS_H
#define CAMPAIGN_GAME_AI_SRA_PROPS_H

#include "sra.h"

class UClass;
class AEAIController;
class AActor;
class AEGameplayObject;

// EchelonAI.ESRAElectrostatic: 0x300 bytes
class AESRAElectrostatic : public AESRA {
public:
    AEGameplayObject *ElectroGO;

    DECLARE_LAZY_CLASS_IN(AESRAElectrostatic, L"EchelonAI")

    virtual ~AESRAElectrostatic() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable(AEAIController *poController) const;  // 166: 0x5a6b0
    virtual UBOOL GetFocus(const AActor **poFocus, const UBOOL bSecondPart) const;  // 167: 0x5a4c0
    virtual UBOOL GetActionLocation(const AEAIController *poUser, FVector *pvecLoc,
        const UBOOL bSecondAction) const;  // 169: 0x5a6a0
};

// EchelonAI.ESRAKickable: 0x304 bytes
class AESRAKickable : public AESRA {
public:
    AEGameplayObject *SRAGO;
    UClass *SRAGOClass;  // class<Echelon.EGameplayObject>

    DECLARE_LAZY_CLASS_IN(AESRAKickable, L"EchelonAI")

    virtual ~AESRAKickable() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable(AEAIController *poController) const;  // 166: 0x5ad30
    virtual UBOOL GetFocus(const AActor **poFocus, const UBOOL bSecondPart) const;  // 167: 0x5a960
    virtual UBOOL GetActionLocation(const AEAIController *poUser, FVector *pvecLoc,
        const UBOOL bSecondAction) const;  // 169: 0x5abd0
    virtual UBOOL ApplyImpulse(const AEAIController *poKicker);  // 170: 0x5ab30
};

// EchelonAI.ESRAPickable: 0x304 bytes
class AESRAPickable : public AESRA {
public:
    AEGameplayObject *SRAGO;
    UClass *SRAGOClass;  // class<Echelon.EGameplayObject>

    DECLARE_LAZY_CLASS_IN(AESRAPickable, L"EchelonAI")

    virtual ~AESRAPickable() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable(AEAIController *poController) const;  // 166: 0x5b2d0
    virtual UBOOL GetFocus(const AActor **poFocus, const UBOOL bSecondPart) const;  // 167: 0x5aee0
    virtual UBOOL GetAttachee(AActor **poAttachee);  // 168: 0x5af20
    virtual UBOOL GetActionLocation(const AEAIController *poUser, FVector *pvecLoc,
        const UBOOL bSecondAction) const;  // 169: 0x5b070
};

#endif // CAMPAIGN_GAME_AI_SRA_PROPS_H
