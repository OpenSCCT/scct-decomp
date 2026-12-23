// versus_mover_raytrace_keys.cpp -- moving a mover to the key its lighting is computed for
// guess: the locals that name the key and the two tables. The bytes ask for some such locals.
#include "versus_build.h"
#include "versus_unreal_object.h"

struct FVector {
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
};

struct FRotator {
    INT Pitch, Yaw, Roll;
    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    FRotator operator+(const FRotator &R) const
    {
        return FRotator(Pitch + R.Pitch, Yaw + R.Yaw, Roll + R.Roll);
    }
};

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

class AActor;

class FCollisionOctree {
public:
    void __stdcall RemoveActor(AActor *Actor);          // RVA 0x119a20
};

// The same class: 0x1198a0 is recorded under this name.
class FCollisionOctreeA {
public:
    void AddActor(AActor *Actor);                       // RVA 0x1198a0
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x3a48 - 0x28];
    FCollisionOctree *Hash;
};

extern const FVector &GMath_Zero;                       // VA 0x10ccacc0

class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void UnkFunc_109afc90();                    // vtable offset +0x84
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void SetWorldRaytraceKey();                 // vtable offset +0x138
    virtual void SetBrushRaytraceKey();                 // vtable offset +0x13c

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;
    BYTE unk_ec[0x1a4 - 0xec];
    ULevel *XLevel;
    BYTE unk_1a8[0x2f0 - 0x1a8];
    DWORD unk_2f0_0 : 12;
    DWORD bCollideActors : 1;
    DWORD unk_2f0_13 : 19;
};

class AMover : public AActor {
public:
    virtual void UnkFunc_109afc90();
    virtual void SetWorldRaytraceKey();
    virtual void SetBrushRaytraceKey();

    BYTE unk_2f4[0x31c - 0x2f4];
    FVector KeyPos[8];
    FVector BasePos;
    FVector OldPos;
    FVector OldPrePivot;
    FVector SavedPos;
    FRotator KeyRot[8];
    FRotator BaseRot;
    FRotator OldRot;
    FRotator SavedRot;
    BYTE unk_430[0x4df - 0x430];
    BYTE KeyNum;
    BYTE unk_4e0[2];
    BYTE WorldRaytraceKey;
    BYTE BrushRaytraceKey;
};

// AMover::SetWorldRaytraceKey -- moves to the key that lights the world, 255 for none
void AMover::SetWorldRaytraceKey()
{
    if (WorldRaytraceKey != 255) {
        WorldRaytraceKey = Clamp((INT)WorldRaytraceKey, 0, 7);
        if (bCollideActors && XLevel->Hash)
            XLevel->Hash->RemoveActor(this);
        INT Key = WorldRaytraceKey;
        FVector *Positions = KeyPos;
        FRotator *Rotations = KeyRot;
        Location = Positions[Key] + BasePos;
        Rotation = BaseRot + Rotations[Key];
        if (bCollideActors && XLevel->Hash)
            ((FCollisionOctreeA *)XLevel->Hash)->AddActor(this);
    }
}

// AMover::SetBrushRaytraceKey -- moves to the key the mover's own surfaces are lit at
void AMover::SetBrushRaytraceKey()
{
    BrushRaytraceKey = Clamp((INT)BrushRaytraceKey, 0, 7);
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    INT Key = BrushRaytraceKey;
    FVector *Positions = KeyPos;
    FRotator *Rotations = KeyRot;
    Location = Positions[Key] + BasePos;
    Rotation = BaseRot + Rotations[Key];
    if (bCollideActors && XLevel->Hash)
        ((FCollisionOctreeA *)XLevel->Hash)->AddActor(this);
}

// AMover::UnkFunc_109afc90 -- moves back to the current key and clears the saved placement
void AMover::UnkFunc_109afc90()
{
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    FVector *Positions = KeyPos;
    FRotator *Rotations = KeyRot;
    Location = BasePos + Positions[KeyNum];
    Rotation = BaseRot + Rotations[KeyNum];
    if (bCollideActors && XLevel->Hash)
        ((FCollisionOctreeA *)XLevel->Hash)->AddActor(this);
    SavedPos = GMath_Zero;
    SavedRot = FRotator(0, 0, 0);
}
