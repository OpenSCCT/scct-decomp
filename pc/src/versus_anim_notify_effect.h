// versus_anim_notify_effect.h -- the classes that the effect notifies of an animation touch
//
// Member names and offsets of the actor and notify classes come from the script packages.
#ifndef VERSUS_ANIM_NOTIFY_EFFECT_H
#define VERSUS_ANIM_NOTIFY_EFFECT_H

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef unsigned char BYTE;

enum EName { NAME_None = 0 };

struct FName {
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
};

struct FCoords;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector TransformVectorBy(const FCoords &Coords) const; // 0x40b60
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;

    FCoords() {}
    FCoords operator*(const FCoords &Coords) const;         // 0x92d00
    FCoords operator*(const FRotator &Rot) const;           // 0x40f40
    FCoords operator/(const FRotator &Rot) const;           // 0x411a0
    FCoords Inverse() const;                                // 0x50220
    FRotator OrthoRotation() const;                         // 0x50770
};

void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    T &operator()(INT i) { return Data[i]; }
    INT Num() const { return ArrayNum; }
};

class UClass;

class UObject {
public:
    virtual void QueryInterface();

    BYTE unk_4[0x24 - 0x4];
    UClass *Class;                                          // 0x24

    inline UBOOL IsA(UClass *SomeBase) const;
    UBOOL IsValid();
};

class UClass : public UObject {
public:
    UClass *SuperField;                                     // 0x28
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *Super = Class; Super; Super = Super->SuperField)
        if (Super == SomeBase)
            return 1;
    return 0;
}

// Object, if it is of class T or of a class made from it.
template <class T> T *Cast(UObject *Object)
{
    if (Object)
        for (UClass *Super = Object->Class; Super; Super = Super->SuperField)
            if (Super == &T::PrivateStaticClass)
                return (T *)Object;
    return 0;
}

class AActor;
class APawn;
class UMesh;

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    INT FindBoneIndex(FName BoneName);                      // 0xb57b0
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);   // 0xb7b50

    static UClass PrivateStaticClass;
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;                                // 0x2c

    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator); // 0x11a3d0
    UBOOL __stdcall DestroyActor(AActor *Actor, UBOOL bNetForce); // 0x11a790
};

class AActor : public UObject {
public:
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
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
    virtual void VirtualSlot33();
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
    virtual void SetBase(AActor *NewBase, const FVector &NewFloor, UBOOL bNotifyActor); // slot 47

    BYTE unk_28[0x80 - 0x28];
    FVector Location;                                       // 0x80
    BYTE unk_8c[0xa4 - 0x8c];
    FVector RelativeLocation;                               // 0xa4
    FVector DrawScale3D;                                    // 0xb0
    BYTE unk_bc[0xe0 - 0xbc];
    FRotator Rotation;                                      // 0xe0
    FRotator RelativeRotation;                              // 0xec
    BYTE unk_f8[0x104 - 0xf8];
    AActor *Owner;                                          // 0x104
    BYTE unk_108[0x1a4 - 0x108];
    ULevel *XLevel;                                         // 0x1a4
    BYTE unk_1a8[0x1bc - 0x1a8];
    UMesh *Mesh;                                            // 0x1bc
    BYTE unk_1c0[0x23c - 0x1c0];
    FLOAT DrawScale;                                        // 0x23c
    BYTE unk_240[0x2b8 - 0x240];
    FName AttachmentBone;                                   // 0x2b8
    FName Tag;                                              // 0x2bc

    UBOOL AttachToBone(AActor *Attachment, FName BoneName); // 0x91840
};

class UAnimNotify : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
};

class UAnimNotify_Effect : public UAnimNotify {
public:
    UClass *EffectClass;                                    // 0x2c
    FName Bone;                                             // 0x30
    FVector OffsetLocation;                                 // 0x34
    FRotator OffsetRotation;                                // 0x40
    DWORD Attach : 1;                                       // 0x4c
    FName Tag;                                              // 0x50
    FLOAT DrawScale;                                        // 0x54
    FVector DrawScale3D;                                    // 0x58
    AActor *LastSpawnedEffect;                              // 0x64

    void Notify(UMeshInstance *Instance, AActor *Owner);
};

class UAnimNotify_DestroyEffect : public UAnimNotify {
public:
    FName DestroyTag;                                       // 0x2c
    DWORD bExpireParticles : 1;                             // 0x30

    void Notify(UMeshInstance *Instance, AActor *Owner);
};

#endif
