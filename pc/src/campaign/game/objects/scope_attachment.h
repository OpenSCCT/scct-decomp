// scope_attachment.h -- AEScopeAttachment
#ifndef CAMPAIGN_GAME_OBJECTS_SCOPE_ATTACHMENT_H
#define CAMPAIGN_GAME_OBJECTS_SCOPE_ATTACHMENT_H

#include "weapon_attachment.h"
#include "../event_names.h"

class AEPlayerController;
class UESniperNoise;

enum eUseViewDir {
    eUseViewDir_None,
    eUseViewDir_AsIs,
    eUseViewDir_AddAccuracy,
};

// Echelon.EScopeAttachment: 0x454 bytes, 186 virtual functions
class AEScopeAttachment : public AEWeaponAttachment {
public:
    TArrayNoInit<FLOAT> FOVs;
    TArrayNoInit<FLOAT> ZoomLevel;
    INT FOVIndex;
    FRotator ScopeNoisedRotation;
    DWORD bScopeMode : 1;
    DWORD bCheckBreathing : 1;
    UESniperNoise *Sn;
    FLOAT LastScopeModeTime;
    AEPlayerController *EPC;

    virtual ~AEScopeAttachment() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL GetFireEnd(FVector &fireEnd);

    // New virtual functions, with their slots.
    virtual eUseViewDir GetViewDir(FRotator &viewRot);  // 184
    virtual void ToggleScope(UBOOL b);  // 185

    // Functions that scripts call.
    void execToggleScope(FFrame &Stack, void *const Result);
    void execGetViewDir(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventResetNoise()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ResetNoise), 0);
    }
    void eventRecoil(FLOAT extraScale)
    {
        struct {
            FLOAT extraScale;
        } Parms;
        Parms.extraScale = extraScale;
        ProcessEvent(FindFunctionChecked(ECHELON_Recoil), &Parms);
    }
    FLOAT eventGetFatigueLevel()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetFatigueLevel), &Parms);
        return Parms.ReturnValue;
    }

    DECLARE_LAZY_CLASS_IN(AEScopeAttachment, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_SCOPE_ATTACHMENT_H
