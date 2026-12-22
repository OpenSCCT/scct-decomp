// versus_level_check_encroachment_link.cpp -- bodies ULevel::CheckEncroachment needs in the link
//
// The link takes register conventions, and what a call leaves alone, from these bodies.
#include "versus_level_encroachment_layout.h"

struct FGlobalMath {
    void SinCos(INT Angle, FLOAT *S, FLOAT *C);
};
extern FGlobalMath GMath;

// AActor::LocalToWorld (0x9e5b0)
FMatrix &AActor::LocalToWorld(FMatrix &Result) const
{
    FLOAT SR, SP, SY;
    FLOAT CR, CP, CY;
    GMath.SinCos(Rotation.Yaw, &SY, &CY);
    GMath.SinCos(Rotation.Pitch, &SP, &CP);
    GMath.SinCos(Rotation.Roll, &SR, &CR);

    FLOAT LX = Location.X, LY = Location.Y, LZ = Location.Z;
    FLOAT PX = PrePivot.X, PY = PrePivot.Y, PZ = PrePivot.Z;
    FLOAT DX = DrawScale3D.X * DrawScale;
    FLOAT DY = DrawScale3D.Y * DrawScale;
    FLOAT DZ = DrawScale3D.Z * DrawScale;

    FLOAT CPSY = CP * SY, CPCY = CP * CY;
    Result.M[0][0] = CPCY * DX;
    Result.M[0][1] = CPSY * DX;
    Result.M[0][2] = SP * DX;
    Result.M[0][3] = 0.f;
    FLOAT SRSP = SR * SP, SRSPSY = SRSP * SY, CRSY = CR * SY, CRCY = CR * CY, SRCP = SR * CP,
           SRCY = SR * CY, SRCYSP = SRCY * SP;
    Result.M[1][0] = (SRCYSP - CRSY) * DY;
    Result.M[1][1] = (CRCY + SRSPSY) * DY;
    Result.M[1][2] = -(SRCP * DY);
    Result.M[1][3] = 0.f;
    FLOAT SRSY = SR * SY, CRCYSP = CRCY * SP, CRSYSP = CRSY * SP, CRCP = CR * CP;
    Result.M[2][0] = -(CRCYSP + SRSY) * DZ;
    Result.M[2][1] = (SRCY - CRSYSP) * DZ;
    Result.M[2][2] = CRCP * DZ;
    Result.M[2][3] = 0.f;
    Result.M[3][3] = 1.f;
    FLOAT TX = DX * PX, TY = DY * PY, TZ = DZ * PZ;
    Result.M[3][0] = LX - TX * CPCY + (CRSY - SRCYSP) * TY + (CRCYSP + SRSY) * TZ;
    Result.M[3][1] = LY - ((SRCY - CRSYSP) * TZ + (CRCY + SRSPSY) * TY + TX * CPSY);
    Result.M[3][2] = LZ - (TX * SP - TY * SRCP + TZ * CRCP);
    return Result;
}

struct FOctreeNodeBounds {
    FVector Center;
    FLOAT   HalfExtent;
};
extern FOctreeNodeBounds RootNodeBounds;    // 0x373c9c

class FOctreeNode {
public:
    void ActorEncroachmentCheck(FCollisionOctree *Octree, const FOctreeNodeBounds *Bounds);
};

// FCollisionOctree::ActorEncroachmentCheck (0x11a230)
FCheckResult *FCollisionOctree::ActorEncroachmentCheck(FMemStack &Mem, AActor *Actor,
                                                       FVector Location, FRotator Rotation,
                                                       DWORD TraceFlags, DWORD ExtraNodeFlags)
{
    ChkMem = &Mem;
    ChkTraceFlags = TraceFlags;
    ChkExtraNodeFlags = ExtraNodeFlags;
    ChkResult = 0;
    ChkActor = Actor;
    CheckTag++;
    Exchange(Location, Actor->Location);
    Exchange(Rotation, Actor->Rotation);
    ChkBox = Actor->GetPrimitive()->GetCollisionBoundingBox(Actor);
    if (ChkBox.IsValid())
        RootNode->ActorEncroachmentCheck(this, &RootNodeBounds);
    Exchange(Location, Actor->Location);
    Exchange(Rotation, Actor->Rotation);
    return ChkResult;
}

struct AActor_eventEncroachedBy_Parms {
    AActor *Other;
};

// The script event EncroachedBy.
void AActor::eventEncroachedBy(AActor *Other)
{
    if (IsProbing(NAME_EncroachedBy)) {
        AActor_eventEncroachedBy_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_EncroachedBy), &Parms);
    }
}

struct AActor_eventEncroachingOn_Parms {
    AActor  *Other;
    BITFIELD ReturnValue;
};

// The script event EncroachingOn (0x11dc50).
UBOOL AActor::eventEncroachingOn(AActor *Other)
{
    AActor_eventEncroachingOn_Parms Parms;
    Parms.ReturnValue = 0;
    if (IsProbing(NAME_EncroachingOn)) {
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_EncroachingOn), &Parms);
    }
    return Parms.ReturnValue;
}
