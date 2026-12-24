// sra.h -- AESRA, a small scene that an idle character can play, and UESRAManager, which hands them out
#ifndef CAMPAIGN_GAME_AI_SRA_H
#define CAMPAIGN_GAME_AI_SRA_H

#include "../../actor/actor.h"

class UClass;
class AGameInfo;
class AEPlayerController;
class AEAIController;
class AActor;
class AEPattern;
class AESRA;
class ALevelInfo;
class USound;

// Echelon.ESRA: 0x2fc bytes
class AESRA : public AActor {
public:
    FLOAT fLastPlayedTime;
    DWORD bCachedVisibility : 1;
    DWORD bCurrentlyUsed : 1;
    AEPattern *SRAPattern;
    UClass *SRAPatternClass;  // class<Echelon.EPattern>
    FVector MoveTo_RelativeLocation;
    FName Entry_AnimName;
    FName Anim_AnimName;
    USound *Anim_Sound;
    DWORD Anim_RootMotion : 1;
    FName AnimB_AnimName;
    USound *AnimB_Sound;
    DWORD AnimB_RootMotion : 1;
    FName Exit_AnimName;
    FName MoveToB_AnimName;
    INT Attach_MemberIndex;
    FName Attach_BoneName;

    virtual ~AESRA() { ConditionalDestroy(); }

    // New virtual functions, with their slots.
    virtual UBOOL IsAvailable(AEAIController *poController) const;  // 166: 0x30f610
    virtual UBOOL GetFocus(const AActor **poFocus, const UBOOL bSecondPart) const;  // 167: 0x30f3e0
    virtual UBOOL GetAttachee(AActor **poAttachee);  // 168: 0x30f400
    virtual UBOOL GetActionLocation(const AEAIController *poUser, FVector *pvecLoc,
        const UBOOL bSecondAction) const;  // 169: 0x30f7e0
    virtual UBOOL ApplyImpulse(const AEAIController *poKicker);  // 170: 0x5a7e0

    UBOOL CalculateVisibility(const AGameInfo *poGameInfo);
    UBOOL GetCachedVisibility() const;
    UBOOL Setup(AEAIController *poUser, AEAIController *poOptionalUser = 0);
    UBOOL Use();
    UBOOL ReleaseOwnerLock();
    UBOOL AttachOn();
    UBOOL AttachOff();
    UBOOL AnimNotify(const AEAIController *poNotifier) const;
    UBOOL IsVisibleTo(const AEPlayerController *poPC) const;

    void execAnimNotify(FFrame &Stack, void *const Result);
    void execGetFocus(FFrame &Stack, void *const Result);
    void execApplyImpulse(FFrame &Stack, void *const Result);
    void execGetActionLocation(FFrame &Stack, void *const Result);
    void execReleaseOwnerLock(FFrame &Stack, void *const Result);
    void execAttachOn(FFrame &Stack, void *const Result);
    void execAttachOff(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AESRA, L"Echelon")
};

// Echelon.ESRAManager: 0x3c bytes
class UESRAManager : public UObject {
public:
    TArrayNoInit<AESRA *> SRAList;
    INT iCurrentSRAIndex;
    ALevelInfo *LevelRef;

    DECLARE_LAZY_CLASS_IN(UESRAManager, L"Echelon")

    virtual ~UESRAManager() { ConditionalDestroy(); }

    void Subscribe(AESRA *poSRA);
    void Unsubscribe(const AESRA *poSRA);
    void UpdateVisibility();
    AESRA *GetAvailableSRA(AEAIController *poController) const;
};

#endif // CAMPAIGN_GAME_AI_SRA_H
