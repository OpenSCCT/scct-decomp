// sb_rope_actor.h -- AESBRopeActor
#ifndef CAMPAIGN_GAME_OBJECTS_SB_ROPE_ACTOR_H
#define CAMPAIGN_GAME_OBJECTS_SB_ROPE_ACTOR_H

#include "../../softbody/soft_body_actor.h"

class UPrimitive;
class AActor;

// EchelonIngredient.ESBRopeActor: 0x38c bytes, 170 virtual functions
class AESBRopeActor : public AESoftBodyActor {
public:
    FLOAT scaleU;
    FLOAT lengthV;
    INT nbSeg;
    FLOAT Length;
    FLOAT Radius;
    INT nbSide;
    INT prevNbSeg;
    FLOAT prevLength;
    INT prevNbSide;

    AESBRopeActor();
    virtual ~AESBRopeActor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UPrimitive *ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags, UBOOL &bProjHit);
    virtual void PostEditChange();

    // New virtual functions, with their slots.
    virtual void Build();  // 170

    DECLARE_LAZY_CLASS_IN(AESBRopeActor, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_SB_ROPE_ACTOR_H
