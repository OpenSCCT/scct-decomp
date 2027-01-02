// sb_patch_actor.h -- AESBPatchActor
#ifndef CAMPAIGN_GAME_OBJECTS_SB_PATCH_ACTOR_H
#define CAMPAIGN_GAME_OBJECTS_SB_PATCH_ACTOR_H

#include "../../softbody/soft_body_actor.h"

class UPrimitive;
class AActor;

// EchelonIngredient.ESBPatchActor: 0x394 bytes, 170 virtual functions
class AESBPatchActor : public AESoftBodyActor {
public:
    FLOAT scaleU;
    FLOAT scaleV;
    INT nbU;
    INT nbV;
    FLOAT Ulength;
    FLOAT Vlength;
    DWORD TopLeftFixed : 1;
    DWORD TopRightFixed : 1;
    DWORD BottomLeftFixed : 1;
    DWORD BottomRightFixed : 1;
    DWORD TopFixed : 1;
    DWORD BottomFixed : 1;
    DWORD LeftFixed : 1;
    DWORD RightFixed : 1;
    DWORD prevTopLeftFixed : 1;
    DWORD prevTopRightFixed : 1;
    DWORD prevBottomLeftFixed : 1;
    DWORD prevBottomRightFixed : 1;
    DWORD prevTopFixed : 1;
    DWORD prevBottomFixed : 1;
    DWORD prevLeftFixed : 1;
    DWORD prevRightFixed : 1;
    INT prevNbU;
    INT prevNbV;
    FLOAT prevUlength;
    FLOAT prevVlength;

    AESBPatchActor();
    virtual ~AESBPatchActor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UPrimitive *ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags, UBOOL &bProjHit);
    virtual void PostEditChange();

    // New virtual functions, with their slots.
    virtual void Build();  // 170

    DECLARE_LAZY_CLASS_IN(AESBPatchActor, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_SB_PATCH_ACTOR_H
